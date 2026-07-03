# myIcoFoam：逐行注释的 icoFoam 求解器

官方 `icoFoam`（瞬态、层流、不可压缩，PISO 算法）的注释版，
是理解 OpenFOAM 编程的最佳起点——不到 150 行就实现了完整的 CFD 求解器。

参考：OpenFOAM v2312 源码 `$FOAM_APP/solvers/incompressible/icoFoam/`。

## PISO 算法流程（对应 myIcoFoam.C 中的代码块）

```
每个时间步：
1. 动量预测   ：用上一步压力解动量方程 → 得到不满足连续性的速度 U*
2. 压力修正 ×N：
   a. 由动量方程系数组装压力泊松方程 ∇·( (1/A)∇p ) = ∇·(H/A)
   b. 解出新压力 p
   c. 用新压力显式修正速度与通量，使其满足连续性
3. 进入下一时间步
```

## 编译与运行

```bash
# 需先 source OpenFOAM 环境
cd programming/myIcoFoam
wmake                                   # 可执行文件安装到 $FOAM_USER_APPBIN
cd ../../cases/01-cavity
./Allclean && blockMesh
myIcoFoam                               # 与官方 icoFoam 结果一致
```

## 建议练习

1. 在时间循环里打印全场最大速度：`Info << max(mag(U)).value() << endl;`
2. 把黏性项从隐式 `fvm::laplacian` 改为显式 `fvc::laplacian`，观察稳定性变差
3. 仿照 `scalarTransportFoam` 增加一个被动标量 T 的输运方程
