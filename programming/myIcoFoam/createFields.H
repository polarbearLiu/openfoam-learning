// createFields.H —— 构造求解所需的全部场对象
// 被 myIcoFoam.C #include；这是 OpenFOAM 求解器的标准组织方式

// ---------- 压力场 p ----------
Info<< "Reading field p\n" << endl;

volScalarField p                    // 单元中心标量场
(
    IOobject
    (
        "p",                        // 对象名 = 磁盘上的文件名（0/p）
        runTime.timeName(),         // 从当前时间目录读取
        mesh,
        IOobject::MUST_READ,        // 必须存在，读不到就报错退出
        IOobject::AUTO_WRITE        // runTime.write() 时自动写盘
    ),
    mesh                            // 场定义在这套网格上（含边界条件的构造）
);

// ---------- 速度场 U ----------
Info<< "Reading field U\n" << endl;

volVectorField U
(
    IOobject
    (
        "U",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);

// ---------- 面通量 phi ----------
// phi = U_f · Sf：速度插值到面心后与面积矢量点积，单位 m³/s
// createPhi.H：若时间目录中存在 phi 则读取（续算），否则由 U 计算生成
#include "createPhi.H"

// ---------- 物性：运动黏度 nu ----------
Info<< "Reading transportProperties\n" << endl;

IOdictionary transportProperties    // 带 IO 能力的字典对象
(
    IOobject
    (
        "transportProperties",
        runTime.constant(),         // 从 constant/ 目录读取
        mesh,
        IOobject::MUST_READ_IF_MODIFIED,   // 运行中被修改会自动重读
        IOobject::NO_WRITE
    )
);

// 读取带量纲标量 nu；getOrDefault 亦可提供默认值
dimensionedScalar nu
(
    "nu",
    dimViscosity,                   // 预定义量纲 [0 2 -1 0 0 0 0]，读取时会校验
    transportProperties
);

// ---------- 压力参考点 ----------
// 封闭流场（如方腔）压力只有梯度有意义，须在 fvSolution 的 PISO 子字典
// 中指定 pRefCell/pRefValue，由 pisoControl 读取（见主程序 setReference）
