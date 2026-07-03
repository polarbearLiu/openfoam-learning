# 案例 03：溃坝流动（dam break，VOF 两相流）

自由表面流动入门：矩形水箱左下角的水柱在重力作用下坍塌、冲击右壁、翻卷。
`interFoam` 求解器，VOF（Volume of Fluid）方法追踪水气界面。

- 计算域：0.6 m × 0.6 m 水箱（2D），初始水柱 0.15 m 宽 × 0.3 m 高
- 相分数场 `alpha.water`：1 = 纯水，0 = 纯空气，界面处 0~1 过渡
- 学习重点：`setFields` 初始化、p_rgh、可调时间步（`maxCo`/`maxAlphaCo`）

## 运行

```bash
./Allrun
# 内部执行：
#   blockMesh                      生成网格
#   cp -r 0.orig 0                 恢复干净初始场（setFields 会改写 0/，故用 0.orig 存模板）
#   setFields                      把水柱区域的 alpha.water 置 1
#   interFoam                      求解 1 秒物理时间
paraFoam        # 显示 alpha.water，播放动画看水柱坍塌
```

## 学习要点

1. `p_rgh = p - rho*g*h`：去掉静水压后的压力，边界条件更好给
2. `controlDict` 中 `adjustTimeStep yes` + `maxAlphaCo 1`：界面附近自动缩小时间步
3. `fvSolution` 中 `MULES` 参数（`cAlpha` 界面压缩）对界面清晰度的影响
4. 练习：把水柱加宽/加高，或把 `atmosphere` 改成封闭壁面观察气垫效应
