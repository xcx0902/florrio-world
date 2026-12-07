# World 花瓣回充时间核对（2026-12-03）

来源为 `reference/b7216fcf/exports/petals.jsonl` 的原客户端 `reloadTime`，单位从毫秒换算为秒。下表覆盖全部 118 种花瓣、1,030 个 `exported` 稀有度条目；不把 `empty` 槽补成可用稀有度。时间为未应用回充天赋及其他倍率的基础值；激活等待与换装冷却分别计算，不列入破损后的基础回充。

原导出仅在回充时间变化时写出 `reloadTime`。运行时按 Common→Unique 继承同一花瓣最近一次明确的值，明确的 0 会覆盖先前值。修复前，94 种花瓣的 746 个稀有度条目因缺省值被误当成 0；另有 19 个条目继承的值本来就是 0。共 921 个条目有可解析的回充时间，其余 109 个条目属于 15 种被动花瓣，没有声明回充时间。

Basic 与 Sawblade 的 Common–Eternal 都是 2.5 秒。Common Basic 正常是因为该档明确写出了 2500 ms；更高稀有度的 Basic 和 Sawblade 都需要继承这个值。Sawblade 没有专属的即时恢复机制。

数值按最多 9 位有效数字显示；加载与测试保留原导出的完整数值精度。`tests/native/catalog_test.cpp` 对全部条目逐项比对原导出；`tests/native/combat_test.cpp` 验证 Basic 与 Common/Mythic/Eternal Sawblade 在 health 为 0 或负数时立即开始回充，且满 2.5 秒才恢复。

| ID | 花瓣 | 基础回充时间（仅有效稀有度） |
| --- | --- | --- |
| 1 | Basic (`basic`) | Common–Eternal: 2.5 s |
| 2 | Light (`light`) | Common–Eternal: 0.8 s |
| 3 | Rock (`rock`) | Common–Eternal: 3 s |
| 4 | Square (`square`) | Common–Unusual: 60 s；Ultra: 120 s；Super: 600 s；Eternal: 3600 s |
| 5 | Rose (`rose`) | Common–Eternal: 3.5 s |
| 6 | Stinger (`stinger`) | Common–Eternal: 10 s |
| 7 | Iris (`iris`) | Common–Eternal: 4 s |
| 8 | Wing (`wing`) | Common–Eternal: 3 s |
| 9 | Missile (`missile`) | Common–Eternal: 1.5 s |
| 10 | Grapes (`grapes`) | Common–Eternal: 1.5 s |
| 11 | Cactus (`cactus`) | Common–Eternal: 1 s |
| 12 | Faster (`faster`) | Common–Eternal: 2.5 s |
| 13 | Bubble (`bubble`) | Common: 2 s；Unusual: 1.75 s；Rare: 1.5 s；Epic: 1.25 s；Legendary: 1 s；Mythic: 0.75 s；Ultra: 0.5 s；Super: 0.25 s；Eternal: 0 s |
| 14 | Pollen (`pollen`) | Common–Eternal: 2 s |
| 15 | Dandelion (`dandelion`) | Common–Eternal: 1 s |
| 16 | Egg (`beetle_egg`) | Common–Eternal: 30 s |
| 17 | Antennae (`antennae`) | Common–Eternal: 未声明（被动） |
| 18 | Heavy (`heavy`) | Common–Eternal: 10 s |
| 19 | Yin Yang (`yin_yang`) | Common–Eternal: 2 s |
| 20 | Web (`web`) | Common–Eternal: 3 s |
| 21 | Honey (`honey`) | Common–Eternal: 2 s |
| 22 | Leaf (`leaf`) | Common–Eternal: 1.8 s |
| 23 | Salt (`salt`) | Common–Unique: 2.5 s |
| 24 | Rice (`rice`) | Common–Eternal: 0.05 s |
| 25 | Corn (`corn`) | Common–Eternal: 7 s |
| 26 | Sand (`sand`) | Common–Eternal: 1.5 s |
| 27 | Pincer (`pincer`) | Common–Eternal: 2.5 s |
| 28 | Yucca (`yucca`) | Common–Eternal: 2.5 s |
| 29 | Magnet (`magnet`) | Common–Eternal: 1.5 s |
| 30 | Yggdrasil (`yggdrasil`) | Common–Eternal: 5 s |
| 31 | Starfish (`starfish`) | Common–Eternal: 1.5 s |
| 32 | Pearl (`pearl`) | Common–Eternal: 4 s |
| 33 | Lightning (`lightning`) | Common–Eternal: 2.5 s |
| 34 | Jelly (`jelly`) | Common–Eternal: 10 s |
| 35 | Claw (`claw`) | Common–Eternal: 3.5 s |
| 36 | Shell (`shell`) | Common–Eternal: 3.5 s |
| 37 | Cutter (`cutter`) | Common–Eternal: 未声明（被动） |
| 38 | Dahlia (`dahlia`) | Common–Eternal: 1.5 s |
| 39 | Uranium (`uranium`) | Common–Eternal: 2.5 s |
| 40 | Sponge (`sponge`) | Common–Eternal: 2.5 s |
| 41 | Soil (`soil`) | Common–Eternal: 2.5 s |
| 42 | Fang (`fang`) | Common–Eternal: 3.5 s |
| 43 | Third Eye (`third_eye`) | Common: 未声明（被动）；Legendary–Eternal: 未声明（被动） |
| 44 | Peas (`peas`) | Common–Eternal: 1.5 s |
| 45 | Stick (`stick`) | Common–Eternal: 4 s |
| 46 | Clover (`clover`) | Common–Eternal: 2.5 s |
| 47 | Powder (`powder`) | Common–Eternal: 4 s |
| 48 | Air (`air`) | Common–Eternal: 未声明（被动） |
| 49 | Basil (`basil`) | Common–Eternal: 2.5 s |
| 50 | Orange (`orange`) | Common–Eternal: 3.5 s |
| 51 | Egg (`ant_egg`) | Common–Eternal: 60 s |
| 52 | Poo (`poo`) | Common–Eternal: 2.5 s |
| 53 | Relic (`relic`) | Common–Eternal: 未声明（被动） |
| 54 | Lotus (`lotus`) | Common–Eternal: 2.5 s |
| 55 | Bulb (`bulb`) | Common–Eternal: 1 s |
| 56 | Cotton (`cotton`) | Common–Eternal: 1.5 s |
| 57 | Carrot (`carrot`) | Common–Eternal: 1 s |
| 58 | Bone (`bone`) | Common–Eternal: 2.5 s |
| 59 | Plank (`plank`) | Common–Eternal: 2.5 s |
| 60 | Tomato (`tomato`) | Common–Eternal: 2.5 s |
| 61 | Mark (`mark`) | Common–Eternal: 1 s |
| 62 | Rubber (`rubber`) | Common–Eternal: 2.5 s |
| 63 | Stinger (`blood_stinger`) | Common–Eternal: 7.5 s |
| 64 | Bur (`bur`) | Common–Eternal: 2 s |
| 65 | Root (`root`) | Common–Eternal: 5 s |
| 66 | Ankh (`ankh`) | Common: 256 s；Unusual: 128 s；Rare: 64 s；Epic: 32 s；Legendary: 16 s；Mythic: 8 s；Ultra: 4 s；Super: 2 s；Eternal: 1 s |
| 67 | Dice (`dice`) | Common–Eternal: 2.5 s |
| 68 | Talisman (`talisman`) | Common–Eternal: 2.5 s |
| 69 | Battery (`battery`) | Common–Eternal: 2.5 s |
| 70 | Amulet (`amulet`) | Common–Eternal: 2 s |
| 71 | Compass (`compass`) | Common–Eternal: 2.5 s |
| 72 | Disc (`disc`) | Common–Eternal: 未声明（被动） |
| 73 | Shovel (`shovel`) | Common: 15 s；Unusual: 13.375 s；Rare: 11.75 s；Epic: 10.125 s；Legendary: 8.5 s；Mythic: 6.875 s；Ultra: 5.25 s；Super: 3.625 s；Eternal: 2 s |
| 74 | Coin (`coin`) | Common–Eternal: 2.5 s |
| 75 | Chip (`chip`) | Common–Eternal: 2.5 s |
| 76 | Card (`card`) | Common–Eternal: 2.5 s |
| 77 | Moon (`moon`) | Common–Eternal: 100 s |
| 78 | Privet (`privet`) | Common: 4 s；Unusual: 2.8 s；Rare: 1.96 s；Epic: 1.372 s；Legendary: 0.960400024 s；Mythic: 0.672280029 s；Ultra: 0.470596008 s；Super: 0.329417206 s；Eternal: 0.230592041 s；Unique: 0.161414429 s |
| 79 | Glass (`glass`) | Common–Eternal: 2.5 s |
| 80 | Corruption (`corruption`) | Common: 未声明（被动）；Ultra–Eternal: 未声明（被动） |
| 81 | Orb (`orb`) | Common–Eternal: 2.5 s |
| 82 | Blueberries (`blueberries`) | Common–Eternal: 0 s |
| 83 | Cotton (`magic_cotton`) | Common–Eternal: 1.5 s |
| 84 | Stinger (`magic_stinger`) | Common–Eternal: 1 s |
| 85 | Leaf (`magic_leaf`) | Common–Eternal: 1.8 s |
| 86 | Cactus (`magic_cactus`) | Common–Eternal: 1 s |
| 87 | Magic Eye (`magic_eye`) | Common–Eternal: 未声明（被动） |
| 88 | Missile (`magic_missile`) | Common–Eternal: 0 s |
| 89 | Stick (`magic_stick`) | Common–Eternal: 4 s |
| 90 | Coral (`coral`) | Common–Eternal: 1.5 s |
| 91 | Bubble (`magic_bubble`) | Common: 2 s；Unusual: 1.75 s；Rare: 1.5 s；Epic: 1.25 s；Legendary: 1 s；Mythic: 0.75 s；Ultra: 0.5 s；Super: 0.25 s；Eternal: 0 s |
| 92 | Nazar (`nazar`) | Common: 60 s；Unusual: 42 s；Rare: 29.4 s；Epic: 20.58 s；Legendary: 14.406 s；Mythic: 10.0842002 s；Ultra: 7.05893994 s；Super: 4.94125781 s；Eternal: 3.45888062 s |
| 93 | Mimic (`mimic`) | Common: 0 s；Ultra–Eternal: 0 s |
| 94 | Mjolnir (`mjolnir`) | Common–Eternal: 10 s；Unique: 8 s |
| 95 | Missile (`mecha_missile`) | Common–Eternal: 1.5 s |
| 96 | Wax (`wax`) | Common–Eternal: 30 s |
| 97 | Leaf (`golden_leaf`) | Common–Eternal: 2.5 s |
| 98 | Cog (`cog`) | Common–Eternal: 2.5 s |
| 99 | Monstera (`monstera`) | Common–Eternal: 2.5 s |
| 100 | Antennae (`mecha_antennae`) | Common–Unique: 未声明（被动） |
| 101 | Laser (`laser`) | Common–Eternal: 5 s |
| 102 | Domino (`domino`) | Common–Eternal: 1 s |
| 103 | Bandage (`bandage`) | Common–Eternal: 未声明（被动） |
| 104 | Crown (`pharaoh_crown`) | Common: 未声明（被动）；Unique: 未声明（被动） |
| 105 | Totem (`totem`) | Common–Eternal: 2.5 s |
| 106 | Triangle (`triangle`) | Common–Eternal: 2 s |
| 107 | Web (`electric_web`) | Common–Eternal: 3 s |
| 108 | Sacrifice (`sacrifice`) | Common–Unique: 未声明（被动） |
| 109 | Sawblade (`sawblade`) | Common–Eternal: 2.5 s |
| 110 | Clay (`clay`) | Common–Eternal: 2 s |
| 111 | Dust (`dust`) | Common–Eternal: 0.8 s |
| 112 | Broccoli (`broccoli`) | Common–Eternal: 2.8 s |
| 113 | Lentil (`lentil`) | Common–Eternal: 2 s |
| 114 | Leaf (`dead_leaf`) | Common–Eternal: 1.8 s |
| 115 | Splitter (`splitter`) | Common: 未声明（被动）；Super–Eternal: 未声明（被动） |
| 116 | Goggles (`goggles`) | Common–Unique: 未声明（被动） |
| 117 | Bean (`bean`) | Common–Eternal: 2 s |
| 118 | Crown (`champion_crown`) | Common: 未声明（被动） |
