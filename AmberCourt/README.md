# 余晖双誓　AMBER COURT

日轮只剩十六格光。先让露恩标记敌人，还是让她把仅有的光留给下一轮治疗？两名英雄共用资源，伊比斯若选择护卫，刚挂上的印记也许就会过期。两人之中任何一人倒下，旅途就会结束。

![可在出手前看到打断和资源余量](Evidence/Court/Oath_07.png)

## 发题与验收

把 [原始开发题](Brief.md)、整个 [Starter](Starter) 和 [来源说明](Origin.md) 单独发给答题者。起始工程是可独立构建的训练场。参考成品和验收答案可留在本地。

- [Reference](Reference) 包含独立的 AmberCourt C++ 工程。两个项目分别编译运行。
- [Agent 试玩与百分制评分](Playbook.md) 提供分步输入、截图、胜负目标、边界值和验收依据。
- [开发与复测记录](Iteration.md) 记录战斗路线搜索、输入与视觉反馈、调整及限制。
- [规则测试](Checks/Trial.cpp)、[输入回放](Checks/Session.py)、[错误规则反例](Checks/Counterexamples.py) 与 [实测摘要](Evidence/Trial.txt) 均可读。

## 实测环境与启动

Windows x64，Epic Launcher 版 Unreal Engine 5.9.0（61469031），Visual Studio 2026，MSVC 14.50.35737，Windows SDK 10.0.26100.0，Python 3.12 标准库。使用带 C++ 游戏开发工具的本机安装和可用的 UE 图形环境。无需服务器、买方工程权限、额外素材或账号接入。引擎、系统工具和构建缓存不在包中。首次加载需要创建缓存，建议使用短英文路径。若更换了工具链请先核对兼容性。

在 x64 Native Tools Command Prompt 中进入解压后的 AmberCourt 根目录。关闭正在使用这两个工程的编辑器。执行首行后粘贴 Unreal 根目录，不带引号，目录下一层应包含 Engine。其余命令沿用同一个窗口。

```bat
set /p UE59=Unreal installation folder
python Checks\Integrity.py
call Reference\Build.cmd
call Reference\Play.cmd
```

Enter 开始。在战斗中按 Q/W/E 选择枪卫技能，A/S/D 选择祭司技能。可以反复修改，Backspace 清空，Enter 才结算。按 1 或 2 选择遗物，H 打开或关闭说明，R 从头开始，Esc 离开。推荐先打 Q+A，再按 E+D 观察打断预览。指令区显示的加减数是光的变化。游戏英文界面，题目和验收说明为中文，单人无声。

## 从干净解包复验

```bat
call Starter\Build.cmd
call Checks\Test.cmd
python Checks\Counterexamples.py
python Checks\Session.py --kit
python Checks\Session.py
python Checks\Session.py --tall
```

以上以先前已执行 Reference 构建为前提。每步成功应返回 0。训练版可单独运行 Starter 下的 Play.cmd。Checks/Test.cmd 用 C++20 编译正式规则。若想评测在起始目录完成的兼容实现，运行 `call Checks\Test.cmd starter`。原始训练版尚未作答，应被完整战斗测试拒绝。Counterexamples 只在临时副本里改动规则，打印的六个 FAILED 是预期捕获的错误，以最后汇总行为准。

Session.py 分别以 1440×810、1280×960 验证控制器输入，把 OathRoute.log 和 Oath_*.png 生成在相应工程的 Saved 中。后一组将更新前一组同名结果，需比较画幅时先另存。截图时固定美术时钟，回合仍由控制器操作推进。包内 Evidence 保留了两种画幅、训练场和过滤机器路径后的日志。也可只复核已保存记录。

```bat
python Checks\Session.py --read Evidence\Yard\Summary.txt --kit
python Checks\Session.py --read Evidence\Court\Summary.txt
python Checks\Session.py --read Evidence\Tall\Summary.txt
```

验证范围为 UE 原生源码工程的编辑器游戏模式。未提供商店发行包、移动端或联网模式。
