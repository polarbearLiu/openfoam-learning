# 案例 02：后台阶湍流（backward-facing step）

经典湍流验证算例（简化版 Pitz-Daily）：来流经过突扩台阶后分离，
在台阶后形成回流区，最终再附着。稳态 RANS，`simpleFoam` + `kEpsilon` 模型。

- 入口速度 10 m/s，ν = 1e-5 m²/s → 充分湍流
- 网格：blockMesh 三块拼接（入口通道 + 台阶下游上/下两块）
- 学习重点：SIMPLE 算法、欠松弛因子、湍流边界条件、壁面函数

## 运行

```bash
./Allrun                      # blockMesh + simpleFoam（稳态迭代 1000 步）
paraFoam                      # 看 U 的 x 分量，台阶后有负值 = 回流区
simpleFoam -postProcess -func yPlus   # 检查壁面 y+ 是否在壁面函数适用区
```

## 学习要点

1. `0/k`、`0/epsilon`、`0/nut` 的入口初值估算方法（见文件内注释）
2. `fvSolution` 中 `relaxationFactors` 的作用：调小更稳、收敛更慢
3. 对流格式对回流区长度的影响：`upwind` vs `linearUpwind`
4. 用 `foamLog log.simpleFoam` 提取残差曲线，判断收敛
