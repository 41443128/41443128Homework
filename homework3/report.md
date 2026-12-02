# 41443128

# 作業三

## 1. 解題說明

本題要使用 Circular Linked List 實作 Polynomial，並依序完成 `ChainNode`、`Chain`、`ChainIterator` 和 `Polynomial`。

每一個多項式的項目使用 `Term` 儲存：

- `coef`：係數
- `exp`：指數

本程式完成多項式輸入、輸出、複製、指定、相加、相減、相乘以及帶入 x 求值。Available Lists 為加分項，本程式沒有實作。

### 解題策略

1. 使用 `ChainNode<T>` 儲存資料與下一個節點的位置。
2. 使用 `Chain<T>` 建立 Circular Linked List 和 header node。
3. 使用 `ChainIterator<T>` 提供基本 iterator 操作。
4. 使用 `Polynomial` 管理 `Chain<Term>`。
5. `NewTerm()` 會依照指數由大到小插入，遇到相同指數時合併係數。
6. 使用 `operator+`、`operator-`、`operator*` 完成運算。
7. 使用 `Evaluate()` 將 x 帶入多項式。
8. 輸入格式為 `n c1 e1 c2 e2 ...`。

例如：

```text
3 5 2 3 1 2 0
```

代表：

$$5x^2+3x+2$$

## 2. Algorithm Design & Programming

### 程式實作

完整程式碼放在：

```text
homework3/src/homework3.cpp
```

### 程式說明

`ChainNode` 是 Linked List 中的一個節點，包含資料 `data` 和下一個節點的 `link`。

`Chain` 會建立 header node，並讓：

```cpp
header->link = header;
```

因此空串列時 header 會指向自己，最後一個節點也會回到 header。

`NewTerm()` 會依照指數大小找到插入位置。如果已有相同指數，就直接把係數相加；若相加後係數變成 0，就刪除該節點。

Copy Constructor 和 Assignment Operator 都會走過原本的 Circular Linked List，再把每一項複製到新的 Polynomial。

加法和減法會將兩個多項式的項目放到新的 Polynomial 中。減法是把第二個多項式的係數改成負數再加入。

乘法會讓 A 的每一項和 B 的每一項互相相乘：

- 新係數 = 兩個係數相乘
- 新指數 = 兩個指數相加

`Evaluate()` 則逐項計算：

$$coef \times x^{exp}$$

最後加總。

## 3. 效能分析

假設多項式 A 有 `m` 項，多項式 B 有 `n` 項。

1. `NewTerm()`：最差需要走完整個 Linked List，因此為 $O(n)$。
2. 加法與減法：需要走過 A 和 B，且每次加入時 `NewTerm()` 還會尋找位置，因此實際時間會比單純的 $O(m+n)$ 高。
3. 乘法：A 的每一項都要和 B 的每一項相乘，基本乘法次數為 $O(mn)$，再加上 `NewTerm()` 的搜尋時間。
4. `Evaluate()`：需要走過每一項，並用迴圈計算 x 的次方，所以時間和項數及指數大小有關。
5. 空間複雜度：Linked List 有 n 個非零項時主要為 $O(n)$。

## 4. 測試與驗證

測試輸入：

```text
A = 3 5 2 3 1 2 0
B = 2 2 1 1 0
```

代表：

$$A=5x^2+3x+2$$

$$B=2x+1$$

| 測試 | 功能 | 預期輸出 |
|---|---|---|
| 1 | A+B | `3 5 2 5 1 3 0` |
| 2 | A-B | `3 5 2 1 1 1 0` |
| 3 | A*B | `4 10 3 11 2 7 1 2 0` |
| 4 | x=2 | `A(2)=28`, `B(2)=5` |
| 5 | 結束 | 程式正常結束 |

## 5. 效能量測

本程式測試的多項式項數不多，因此各功能都可以很快完成。

其中乘法運算量最大。例如 A 有 3 項、B 有 2 項，至少需要：

$$3 \times 2 = 6$$

次項目相乘。

此外每次產生新的項目時，`NewTerm()` 還需要在 Linked List 中找插入位置，因此項數越多時執行時間也會增加。

## 6. 心得討論

這次作業和前一次 Polynomial 作業最大的不同，是將原本的動態陣列改成 Circular Linked List。

一開始比較不熟悉的是 header node。當串列是空的時候，header 會指向自己；有資料後，最後一個節點也會再連回 header。

`NewTerm()` 需要一邊找正確的插入位置，一邊記住前一個節點，這樣才能把新節點接進 Linked List。

這次也練習了 Copy Constructor、Assignment Operator 和 Destructor，讓我更了解物件複製和動態記憶體的處理方式。

完成這次作業後，我對 Circular Linked List、header node、template 和 Polynomial 的實作方式更熟悉。
