# 余晖双誓 · Amber Court

**专家级回合制 RPG 开发题**　Unreal Engine 5.9.0 · Windows x64 · 单人键盘

枪卫和祭司只有十六回合。两人共享一池光，战斗中带着伤势穿过三道门。什么时候该让祭司下印记，什么时候要留光救人？

[**完整题包**](AmberCourt.zip)　·　[环境与启动](AmberCourt/README.md)　·　[原始需求](AmberCourt/Brief.md)　·　[试玩与评分](AmberCourt/Playbook.md)

![第二回合，右侧预览显示本轮打断和 25 点伤害](AmberCourt/Evidence/Court/Oath_07.png)

## 先复现一次打断

下载并完整解压 AmberCourt.zip。按[环境与启动](AmberCourt/README.md)设置 UE59，在 x64 Native Tools Command Prompt 进入 AmberCourt 目录。依次执行 `call Reference\Build.cmd` 和 `call Reference\Play.cmd`。

1. Enter 开局。选 E 和 D 再按 Enter，初始只有 2 光，计划保留，回合不前进。
2. Backspace 清空。选 Q 和 A，按 Enter 后守卫余 34 生命，下一轮有 4 光。
3. 选 E 和 D，确认前对照上图。Enter 后守卫应余 9 生命，敌方攻击及新诅咒被打断。对照[结算](AmberCourt/Evidence/Court/Oath_08.png)。
4. H 查看规则，R 重置，Esc 退出。完整路线、对照组和评分细则见[试玩表](AmberCourt/Playbook.md)。

## 拆题与复验

- **发给答题者**　单独复制 [Brief.md](AmberCourt/Brief.md)、整个 [Starter](AmberCourt/Starter) 和 [Origin.md](AmberCourt/Origin.md)。训练场可独立运行。进行盲测时请单独分发这三项。
- **评测方保留**　[成品](AmberCourt/Reference)、[测试](AmberCourt/Checks)、[实测证据](AmberCourt/Evidence)、[评分表](AmberCourt/Playbook.md)及[设计和开发记录](AmberCourt/Iteration.md)。自制部分的训练、评测、改写与衍生授权见[来源说明](AmberCourt/Origin.md)。不含引擎、编译器或商店发行包。

复核环境为 UE 5.9.0（61469031）、VS 2026、MSVC 14.50.35737、Windows SDK 10.0.26100.0 及 Python 3.12。按[复验顺序](AmberCourt/README.md)从干净目录分别编译双工程。下表摘录实测输出。

|项目|结果|
|---|---|
|C++20 规则| `COURT PASS checks=797865 valid=61504 rejected=45632 paths=6` |
|错误规则对照| `CONTROL PASS 1   MUTATIONS CAUGHT 6` |
|训练场| `YARD PASS 7 checkpoints 161 values` |
|参考成品 1440×810、1280×960| 各 `AMBER PASS 24 checkpoints 552 values` |

[训练场](AmberCourt/Evidence/Yard)、[16∶9](AmberCourt/Evidence/Court) 和 [4∶3](AmberCourt/Evidence/Tall)共 55 张回放截图，在本次同机离屏重放中与原包逐文件相同。截图固定装饰时钟，未测实体键盘延迟。跨硬件复验请以回放状态值和可见行为为准。

压缩包和仓库内 AmberCourt 目录的交付文件相同。原包 SHA-256 为 `d4aba570aae524267845960183b0fb79ed7108e28439ee5428cb71eaa1c49047`。
