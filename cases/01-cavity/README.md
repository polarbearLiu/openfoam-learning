# 案例 01：顶盖驱动方腔流（lid-driven cavity）

OpenFOAM 的 "Hello World"。二维方腔，顶盖以 1 m/s 向右运动，
带动腔内流体形成大涡。层流、不可压缩，用 `icoFoam`（PISO 算法）求解。

- 几何：0.1 m × 0.1 m 方腔（2D，z 方向 1 层网格 + `empty` 边界）
- 雷诺数：Re = U·d/ν = 1×0.1/0.01 = 10（层流）
- 网格：blockMesh 生成 20×20 均匀网格

## 运行

```bash
./Allrun            # = blockMesh + icoFoam
paraFoam            # 可视化：看 U 的矢量图与流线，涡心略偏右上
./Allclean          # 清理结果，恢复初始状态
```

## 学习要点

1. 逐行阅读本目录所有字典文件的注释（尤其 `system/blockMeshDict`）
2. 练习：提高顶盖速度 → Re 增大 → 需要减小 `deltaT` 保持 Co<1
3. 练习：把网格加密到 100×100（`blockMeshDict` 中的 `(20 20 1)`），对比涡结构
