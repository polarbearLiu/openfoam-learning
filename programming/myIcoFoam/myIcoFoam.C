/*---------------------------------------------------------------------------*\
    myIcoFoam：icoFoam 的中文注释学习版

    瞬态、层流、不可压缩牛顿流体求解器，PISO 压力-速度耦合。
    求解方程：
        连续性：∇·U = 0
        动量   ：∂U/∂t + ∇·(UU) = -∇p + ν∇²U      （p 为 p/rho）

    基于 OpenFOAM v2312 官方 icoFoam（GPL v3）。
\*---------------------------------------------------------------------------*/

// fvCFD.H 是"万能头文件"：包含网格、场、fvm/fvc、时间控制等几乎所有常用类
#include "fvCFD.H"
#include "pisoControl.H"    // PISO 循环控制器（读取 fvSolution 的 PISO 子字典）

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

int main(int argc, char *argv[])
{
    argList::addNote("Transient incompressible laminar solver (annotated icoFoam).");

    // 以下 #include 是 OpenFOAM 的惯用套路：每个 .H 是一段可复用的代码片段
    #include "postProcess.H"        // 支持 -postProcess 命令行模式
    #include "addCheckCaseOptions.H"
    #include "setRootCaseLists.H"   // 解析命令行参数（-case 等）
    #include "createTime.H"         // 构造 runTime 对象（读 controlDict）
    #include "createMesh.H"         // 读入 constant/polyMesh → 构造 fvMesh

    // PISO 控制器：管理 nCorrectors、nNonOrthogonalCorrectors 等
    pisoControl piso(mesh);

    #include "createFields.H"       // 见同目录文件：构造 p、U、phi，读 nu
    #include "initContinuityErrs.H" // 初始化连续性误差统计变量

    Info<< "\nStarting time loop\n" << endl;

    // ======================== 时间推进主循环 ========================
    while (runTime.loop())          // 每次调用推进一个 deltaT，到 endTime 返回 false
    {
        Info<< "Time = " << runTime.timeName() << nl << endl;

        #include "CourantNo.H"      // 计算并打印当前 Courant 数（应 < 1）

        // ---------- 第 1 步：动量预测（momentum predictor）----------
        // 用旧压力场解动量方程，得到中间速度 U*（一般不满足连续性）
        fvVectorMatrix UEqn
        (
            fvm::ddt(U)               // ∂U/∂t         隐式（fvm → 进入矩阵）
          + fvm::div(phi, U)          // 对流 ∇·(φU)   隐式，φ 为面通量（线性化）
          - fvm::laplacian(nu, U)     // 黏性 ν∇²U     隐式
        );

        if (piso.momentumPredictor())
        {
            // 右端项：压力梯度显式（fvc → 用已知场求值，进入源项）
            solve(UEqn == -fvc::grad(p));
        }

        // ---------- 第 2 步：PISO 压力修正循环（nCorrectors 次）----------
        while (piso.correct())
        {
            // 把动量方程写成  A_P*U_P = H(U) - ∇p  的形式：
            volScalarField rAU(1.0/UEqn.A());        // 1/A_P：对角系数的倒数
            volVectorField HbyA(constrainHbyA(rAU*UEqn.H(), U, p));
                                                     // H/A：不含压力的"伪速度"

            // 伪速度的面通量（含时间项一致性修正）
            surfaceScalarField phiHbyA
            (
                "phiHbyA",
                fvc::flux(HbyA)
              + fvc::interpolate(rAU)*fvc::ddtCorr(U, phi)
            );

            // 保证边界通量与压力边界条件相容
            adjustPhi(phiHbyA, U, p);
            constrainPressure(p, U, phiHbyA, rAU);

            // ----- 压力泊松方程（可带非正交修正迭代）-----
            while (piso.correctNonOrthogonal())
            {
                // ∇·( (1/A)∇p ) = ∇·(H/A)   ← 由 ∇·U = 0 推出
                fvScalarMatrix pEqn
                (
                    fvm::laplacian(rAU, p) == fvc::div(phiHbyA)
                );

                // 封闭域需要参考压力（fvSolution 的 pRefCell/pRefValue）
                pEqn.setReference(piso.pRefCell(), piso.pRefValue());

                // 最后一次修正+最后一次非正交迭代 → 使用 pFinal 的求解器设置
                pEqn.solve(p.select(piso.finalInnerIter()));

                if (piso.finalNonOrthogonalIter())
                {
                    // 修正面通量：φ = φ_HbyA - (1/A)∇p·Sf   → 精确满足连续性
                    phi = phiHbyA - pEqn.flux();
                }
            }

            #include "continuityErrs.H"   // 打印连续性误差（应是小量）

            // 用新压力修正单元中心速度
            U = HbyA - rAU*fvc::grad(p);
            U.correctBoundaryConditions(); // 按边界条件更新 U 的边界值
        }

        runTime.write();    // 到达写出时刻则把所有场写盘（0.1、0.2、... 目录）

        runTime.printExecutionTime(Info);
    }

    Info<< "End\n" << endl;

    return 0;
}

// ************************************************************************* //
