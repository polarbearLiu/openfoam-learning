# OpenFOAM 学习路径与案例代码

> 面向 CFD / OpenFOAM 初学者的系统学习仓库：包含循序渐进的学习路径、
> 中文注释的经典算例、以及自定义求解器编程入门示例。
>
> 基于 **OpenFOAM v2312（ESI 版，openfoam.com）**，同样适用于 Foundation 版（openfoam.org），
> 个别关键字差异会在注释中说明。

## 仓库结构

```
openfoam-learning/
├── README.md                  # 本文件：总览 + 学习路径
├── docs/                      # 分阶段学习笔记/指南
│   ├── 01-安装与环境.md
│   ├── 02-案例结构与字典文件.md
│   ├── 03-网格划分.md
│   ├── 04-常用求解器与湍流模型.md
│   ├── 05-后处理.md
│   ├── 06-编程与自定义求解器.md
│   └── 07-进阶资源与参考书目.md
├── cases/                     # 中文注释的经典算例（可直接运行）
│   ├── 01-cavity/             # icoFoam：顶盖驱动方腔流（层流，入门第一课）
│   ├── 02-pitzDaily/          # simpleFoam：后台阶湍流（RANS, k-epsilon）
│   └── 03-damBreak/           # interFoam：溃坝两相流（VOF 自由表面）
└── programming/
    └── myIcoFoam/             # 逐行注释的 icoFoam 求解器源码 + 编译说明
```

## 学习路径（建议 8~12 周）

### 阶段 0：预备知识（第 1 周）
- 流体力学基础：N-S 方程、连续性方程、边界层概念
- 有限体积法（FVM）基本思想：控制体、通量、离散格式
- Linux 命令行基础、一门文本编辑器（vim/VS Code）
- 推荐阅读：Moukalled《The Finite Volume Method in CFD》第 1–4 章

### 阶段 1：安装与初体验（第 2 周）
- 安装 OpenFOAM（推荐 Ubuntu 原生或 Docker），见 `docs/01-安装与环境.md`
- 跑通官方 cavity 教程，理解 `blockMesh → 求解器 → paraFoam` 工作流
- 配套算例：`cases/01-cavity/`（每个字典文件都有中文注释）

### 阶段 2：案例结构与字典文件（第 3~4 周）
- 掌握 `0/`、`constant/`、`system/` 三大目录的职责
- 精读 `controlDict`、`fvSchemes`、`fvSolution`，理解离散格式与求解器设置
- 学会修改边界条件、时间步长、写出间隔并观察结果差异
- 见 `docs/02-案例结构与字典文件.md`

### 阶段 3：网格划分（第 5 周）
- `blockMesh`：结构化六面体网格（顶点、块、边界的定义方法）
- `snappyHexMesh`：复杂几何自动网格（STL 导入、加密、边界层）
- 网格质量检查：`checkMesh` 输出解读
- 见 `docs/03-网格划分.md`

### 阶段 4：求解器与湍流模型（第 6~7 周）
- 常用求解器谱系：icoFoam / simpleFoam / pimpleFoam / interFoam / rhoPimpleFoam
- SIMPLE / PISO / PIMPLE 压力-速度耦合算法的区别
- RANS 湍流模型（k-epsilon、k-omega SST）与壁面函数
- 配套算例：`cases/02-pitzDaily/`（湍流）、`cases/03-damBreak/`（两相流）
- 见 `docs/04-常用求解器与湍流模型.md`

### 阶段 5：后处理（第 8 周）
- ParaView / paraFoam 可视化：切片、流线、动画
- `postProcess` 功能对象：残差、力/力矩、采样线、yPlus
- 见 `docs/05-后处理.md`

### 阶段 6：编程入门（第 9~12 周）
- C++ 基础（类、模板、运算符重载）——OpenFOAM 是重度模板化的 C++ 库
- 读懂张量/场代数：`volScalarField`、`fvm::` 与 `fvc::` 的区别
- 从 icoFoam 入手读源码，然后编译自己的求解器
- 配套代码：`programming/myIcoFoam/`（逐行中文注释）
- 见 `docs/06-编程与自定义求解器.md`

## 核心参考资料

| 类型 | 名称 | 说明 |
|------|------|------|
| 官方文档 | [OpenFOAM User Guide](https://www.openfoam.com/documentation/user-guide) | 必读，案例结构与字典的权威说明 |
| 书籍 | Moukalled, Mangani, Darwish《The Finite Volume Method in Computational Fluid Dynamics》 | FVM 理论 + OpenFOAM 实现，理论首选 |
| 书籍 | Marić, Höpken, Mooney《The OpenFOAM Technology Primer》 | 编程入门首选，讲解代码架构 |
| 书籍 | Versteeg & Malalasekera《An Introduction to Computational Fluid Dynamics》 | CFD 通用教材，FVM 经典 |
| 讲义 | Håkan Nilsson（Chalmers）[OpenFOAM 课程讲义](https://www.tfd.chalmers.se/~hani/kurser/OS_CFD/) | 大量学生项目报告，进阶宝库 |
| 教程 | [Wolf Dynamics 培训材料](http://www.wolfdynamics.com/tutorials.html) | 图文并茂的免费 PDF 教程 |
| 教程 | [CFD Direct: OpenFOAM v11 User Guide](https://doc.cfd.direct/openfoam/user-guide-v11/) | Foundation 版官方指南 |
| 代码 | [OpenFOAM-2312 源码](https://develop.openfoam.com/Development/openfoam) | `tutorials/` 目录是最好的老师 |
| 代码 | [jibranhaider/tutorials](https://github.com/jibranhaider) | 高质量入门笔记 |
| 社区 | [CFD Online OpenFOAM 论坛](https://www.cfd-online.com/Forums/openfoam/) | 遇到报错先来这里搜 |
| 中文 | 东岳流体 dyfluid.com | 中文 OpenFOAM 教程与《无痛苦N-S方程笔记》 |

## 快速开始

```bash
# 1. 安装 OpenFOAM（Ubuntu, ESI 版）
curl https://dl.openfoam.com/add-debian-repo.sh | sudo bash
sudo apt-get install openfoam2312-default
source /usr/lib/openfoam/openfoam2312/etc/bashrc

# 2. 运行第一个算例
cd cases/01-cavity
./Allrun          # 依次执行 blockMesh、icoFoam
paraFoam          # 可视化结果（需要图形界面）
```

每个算例目录下均有独立 README 与 `Allrun`/`Allclean` 脚本。
