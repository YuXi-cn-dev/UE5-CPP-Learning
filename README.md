```markdown
UE5 C++ 学习记录

记录学习 UE5 C++ 的第一个月（聚焦 TArray 与 TMap 容器学习）。

📖 9月学习心得

1. TArray（动态数组）:
 理解：底层是连续内存，随机访问极快。
 常用操作：`Add`、`Emplace`、`Remove` 操作很频繁。
 适用场景：适合需要按顺序遍历和索引访问的场景（如物品栏、队列）。
 踩坑感受：UE 自定义的内存管理，和标准库的 `std::vector` 略有不同，需要适应它的扩容机制。

2. TMap（键值对哈希表）:
  理解：基于哈希表实现，核心优势是 `Find` 和 `Contains` 查找效率极高（平均 O(1)）。
  注意事项：不保证元素顺序，键（Key）必须支持哈希。
  适用场景：需要快速根据 ID 查找数据的场景（如根据角色 ID 查属性、查配置表）。

🚀 阶段总结
一个是顺序存储（TArray），一个是键值映射（TMap）。这个月算是把“存东西”和“找东西”给搞明白了。基础已打牢，接下来尝试将这些数据结构应用到简单的 Gameplay 逻辑中，继续加油！

📖 10月学习心得

记录学习 UE5 C++ 的第二个月（聚焦 TSet 容器学习）。

3. TSet（集合）
  理解：TSet 是基于哈希表实现的集合，核心特点是元素唯一。它只关心“某个元素在不在”，不关心顺序，也不做键值映射。
  常用操作：添加、包含判断、移除、获取数量是最常用的操作。重复添加同一个元素不会增加数量，这一点和 TArray 区别很大。
  查找效率：包含判断平均是 O(1)，适合高频判断某个东西是否存在；但如果哈希冲突严重，最坏情况会退化。
  注意事项：TSet 不保证遍历顺序，扩容或重新哈希后顺序也可能变化；不能像 TArray 那样按下标索引访问；自定义结构体作为元素时，需要支持相等比较和哈希。
  适用场景：适合去重、已访问标记、标签集合、唯一 ID 集合、技能或状态是否拥有等“存在性判断”场景。
  踩坑感受：刚开始总想用 TSet 当数组遍历，后来发现它更适合“判断有没有”和“顺便去重”，而不是按顺序存数据。

🚀 阶段总结（补充）
9月把“存东西”和“按 key 找东西”搞明白了，10 月又补上了“判断有没有、顺便去重”的 TSet。现在 TArray 管顺序，TMap 管映射，TSet 管唯一性和存在性判断，三者配合起来能覆盖不少基础 Gameplay 数据结构需求。下一步可以尝试做一些简单的UE C++ Gameplay 岗笔试题。

📖 11月学习心得

记录学习 UE5 C++ 的第二个月（案例实操）。

记录学习 UE5 C++ 的第三个月（聚焦 Gameplay 基础架构与案例实践）。这个月跟着教程完成了包含 Pawn、Characters、Camera、FPSDemo 和 Prop 等多个模块的实战案例，算是真正摸到了 UE 核心框架的门道。

基础框架与实体（Pawn & Characters）

理解：搞懂了 APawn 和 ACharacter 的区别。Pawn 是最基础的“可被控制器（Controller） possessed（附身）的实体”，而 Character 是自带移动组件（CharacterMovement）和碰撞胶囊体（Capsule）的高级版，非常适合做人类形态的角色。
常用操作：重写 SetupPlayerInputComponent 绑定输入，在 BeginPlay 里初始化属性，在 Tick 里处理逐帧逻辑。
踩坑感受：理解了组件化设计的强大。C++ 里用 CreateDefaultSubobject 创建组件，再暴露给蓝图去调参数，这种 C++ 搭骨架、蓝图填血肉的模式效率极高。

相机与视角控制（Camera & PlayerCamera）
理解：相机系统是 Gameplay 的“眼睛”。通过 USpringArmComponent（弹簧臂）来防止相机穿墙，再挂载 UCameraComponent 实现视角切换。
适用场景：第一人称（FPS）通常将相机直接挂在角色头部（或者直接利用 Pawn 的 ControlRotation）；第三人称（TPS）则依赖弹簧臂的缩放与旋转。

踩坑感受：分清 APlayerCameraManager 和 UCameraComponent 的职责。做视角相关逻辑时，一定要搞清楚 GetControlRotation() 和 Actor 自身 GetActorRotation() 的区别，不然很容易出现“鼠标移动视角乱飞”的问题。

道具与交互（Prop）
理解：游戏世界里的可交互物体通常继承自 AActor。配合 UStaticMeshComponent 赋予外观，加上 Collision（碰撞体）来做物理和交互检测。
常用操作：利用 OnComponentBeginOverlap（重叠事件）和 OnComponentHit（阻挡事件）触发交互；或者通过 LineTraceSingleByChannel（射线检测）来实现拾取、射击判定。
适用场景：拾取物、机关、门、武器掉落等。

综合实战（FPSDemo）
理解：把上述模块结合起来，就是一个完整的 Gameplay 闭环。玩家通过 Pawn 移动，通过 Camera 观察，通过射线检测（结合上个月的 TArray 存子弹队列等）与 Prop 发生交互/射击。
踩坑感受：在 C++ 中暴露变量（UPROPERTY）和函数（UFUNCTION）给蓝图极其重要。很多时候逻辑在 C++ 里写得通顺，但在蓝图中继承并调整参数（比如开枪间隔、伤害值）能极大降低试错成本。另外，终于明白了 AActor 生命周期的重要性，如果 BeginPlay 里获取其他 Actor 没做空指针检查，游戏一运行就会 Crash。

🚀 阶段总结（补充）
如果说 9 月和 10 月是在学“如何高效地存数据和找数据”，那么 11 月就是在学“如何让这些数据在游戏世界里活起来”。从 Actor 生命周期，到 Component 组件化组装，再到输入绑定和物理碰撞，UE5 的 Gameplay 框架非常庞大但也极具逻辑美感。

---

*备注1：本仓库仅包含代码部分（Source、Config、uproject），UE C++ Gameplay 岗笔试题(基础版)，UE C++ Gameplay练习案例，不包含美术资产（Content），项目内的代码只是用于学习，克隆后需自行生成 Visual Studio 项目文件。*

*备注2: 11月的案例代码已更新至仓库。由于不含 Content，拉取代码后请自行右键 uproject 生成工程文件。C++ 框架已经完全搭好，蓝图只需要继承对应 C++ 类并挂载基础网格体（StaticMesh）即可跑通案例。*

```
