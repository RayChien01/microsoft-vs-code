# 微軟大戰代碼

- 製作者： 簡睿均、陳冠宇、黃昱叡

- 本遊戲尚在開發中，若要遊玩，可到本 Repo 的 Branch [github.com](https://github.com/RayChien01/microsoft-vs-code/tree/computer-programming-final-project-archive-1230) 下載舊版。

- 本遊戲與任何其他機構及人物無關。若有巧合，純屬雷同。

## 緣起

網路上曾流傳如此笑話：有網友發問，為何我的電腦裡有一個叫做「微軟大戰代碼」的程式？ Microsoft VS Code。

此直譯靈感來自知名遊戲「植物大戰殭屍」，而我們便由此發想，欲開發一款名為「微軟大戰代碼」的遊戲，以致敬這款經典塔防遊戲。想當然耳，「微軟大戰代碼」中分為「微軟」陣營與「代碼」陣營，由玩家扮演其中一方。然而，眾所周知，微軟拉完了，因此我們讓玩家操控「代碼」，抵禦「微軟」的入侵。

> *"Talk is cheap. Show me the code."*  
> — **Linus Torvalds**

## 致謝

- 本遊戲音效來自 Shostakovich: Waltz No. 2。

## 編譯方式

Windows 編譯指令（g++環境）
```
g++ -std=c++20 *.cpp -o main.exe -I SDL3-devel-3.4.20-mingw/SDL3-3.4.20/x86_64-w64-mingw32/include -L SDL3-devel-3.4.20-mingw/SDL3-3.4.20/x86_64-w64-mingw32/lib -lSDL3
``` 

## 基本玩法

在遊戲過程中，玩家需要透過輸入程式碼，操控 $4  \times 4$ 方格內的代碼來擊敗微軟。玩家需要有足夠的 token 才可以放置對應代碼。

- 本遊戲只使用鍵盤操作，程式編輯器游標可使用方向鍵移動。

- 本遊戲有 0 到 9 總共 10 關。每一關都有經開發者測試通過，如果遇到困難，請找找自己問題。

- 本遊戲有音樂，但製作簡單，不影響遊戲。

- 考慮到我朋友 Zhenverse 的智商，在程式第一行輸入 `touch claude 0 0` 即可進入下一關，方便測試。

## 程式語法

以下為遊戲中編譯器的基本行為：

- 指令由上而下依序執行；目前指令完成後才會執行下一個指令，不會跳過尚未完成的指令。
- 對於不需要消耗 token 的函式 (如 `swap`, `rm`)會立即執行。
- 對於需要消耗 token 的函式 （如 `touch`, `callSteveJobs`）會等待到有足夠的 token 才會執行。
- 每一行可以輸入一個函式
- 指令名稱與參數以一個或多個空格區隔。
- 位置參數依序為 row、column；row 由上往下計數，column 由左往右計數。
- 大小寫有分別。

以下為可用函式及語法。`row` 和 `column` 的有效值都是 `0` 到 `3`；row 由上往下計數，column 由左往右計數。關卡編號從 0 開始。

1. `touch [type] [row] [column]` — 放置代碼 （第 0 關解鎖）

   在指定位置放置代碼；若該格已有代碼，直接覆蓋。


   範例：`touch cin 1 2` 會在第 1 row、第 2 column 放置 `cin`。

2. `waitUntil [t]` — 等待指定秒數 （第 1 關解鎖）

   等到本關經過 `t` 秒後，才繼續執行下一個指令。例如 `waitUntil 3` 會等待至第 3 秒。`t` 為整數。此指令不消耗 token。

   範例：`waitUntil 3`

3. `swap [row1] [column1] [row2] [column2]` — 交換兩格的塔（第 1 關解鎖）

   交換兩個位置上的塔。此指令不消耗 token。

   範例：`swap 0 1 2 3`

4. `rm [row] [column]` — 移除塔（第 2 關解鎖）

   移除指定位置的塔。若該格有塔，會返還 10 token。此指令不消耗 token。

   範例：`rm 1 2`

5. `callSteveJobs` — 清除戰場（第 2 關解鎖）

   > *"The only problem with Microsoft is they just have no taste. They have absolutely no taste."*  
   > — **Steve Jobs**

   賈伯斯的產品遠勝微軟，但易於操作的 Mac 不需要會代碼就可以使用。呼叫賈伯斯會消耗 130 token，移除所有代碼塔和目前場上的敵人。

   範例：`callSteveJobs`

6. `getLine [row]` — 清除一列（第 7 關解鎖）

   和 `callSteveJobs`類似，但是只消除第 `[row]` 列，消耗 100 token。

   範例：`getLine 2`


## 代碼種類

   | Code | 解鎖關卡 | 費用 | 效果 |
   | --- | ---: | ---: | --- |
   | `cin` | 0 | 30 token | 每兩秒發射 `>>` 子彈攻擊敵人。 |
   | `new` | 2 | 50 token | 每秒增加 5 token。 |
   | `double` | 4 | 60 token | 每秒發射 `>>` 子彈攻擊敵人。 |
   | `static` | 5 | 20 token | 不會攻擊，血量是 `cin` 的四倍。 |

## 敵人介紹


| 敵人 | 特性 |
| --- |  --- |
| `Windows`  | 對塔造成近戰傷害。 |
| `Word` | 速度是 `Windows`的兩倍。因為`Word` 以擾亂排版聞名，接觸代碼時將整列代碼左移一格，原本最左邊的會掉到 Backroom!|
| `Excel` | `Excel` 非常卓越，血量是 `Windows` 的四倍，攻擊力則是二十倍！ |

## 授權

本專案原始碼公開，**僅限非商業使用**，採用 [PolyForm Noncommercial License 1.0.0](LICENSE.md)。由於禁止商業用途，本專案不屬於 OSI 定義的「開源軟體」。以上為摘要，實際條款以 `LICENSE.md` 為準。

Required Notice: Copyright 2026 RayChien01 (https://github.com/RayChien01), Zhenverse (https://github.com/zhenverse), ronald96419 (https://github.com/ronald96419)

`SDL3-devel-3.4.20-mingw/` 為第三方函式庫，不適用上述授權，仍依其原有條款；SDL3 採 zlib 授權，見 [LICENSE.txt](SDL3-devel-3.4.20-mingw/SDL3-3.4.20/LICENSE.txt)。
