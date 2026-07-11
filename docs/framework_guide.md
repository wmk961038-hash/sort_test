# 排序算法测试框架说明 v2

## 一、项目文件结构

```
sort_test/
├── data/num/quantity/           # 测试数据（只读）
│   ├── 1024/, 2048/, ..., 65536/
│   │   ├── ascending_{N}.txt    # 正序 1..N
│   │   ├── descending_{N}.txt   # 逆序 N..1
│   │   ├── uniform_{N}.txt      # 均匀分布随机整数
│   │   ├── normal_{N}.txt       # 正态分布随机整数
│   │   └── score_{N}.txt        # 结构体：学号 语文 数学 英语 物理 化学 总分
│   └── ...
│
└── src/
    ├── main.cpp                 # 主入口，组装 SortSuite 并调用 runAllSuites
    ├── sorts/                   # ★ 合作者排序接口（每人一个头文件）
    │   ├── sort_wmk.h           # wmk 的 4 个函数声明 + stub
    │   ├── sort_lzy.h           # lzy 的 4 个函数声明 + stub
    │   ├── sort_tzy.h           # tzy 的 4 个函数声明 + stub
    │   └── sort_ltc.h           # ltc 的 4 个函数声明 + stub
    └── utils/                   # 框架基础设施（一般不需改）
        ├── file_io.h            # 数据文件读取
        ├── sort_stats.h         # 计数结构体定义
        ├── stability.h          # 稳定性检测（归并参考 + 逐位比对）
        └── test_runner.h        # SortSuite + 循环测试调度
```

---

## 二、核心数据结构

### 2.1 SortCounters（`sort_stats.h`）

```cpp
struct SortCounters {
    size_t comparisons = 0;   // 数组元素间比较次数
    size_t assignments = 0;   // 数组元素赋值次数
};
```

### 2.2 MemoryRecord（`sort_stats.h`）

预留结构体，**空间复杂度尚未实现**。计划方案：
- 在排序函数签名中增加 `MemoryRecord* mem` 参数
- `mem->aux_bytes`：额外堆分配的字节数（如归并排序的辅助数组）
- `mem->peak_bytes`：峰值总内存 = 输入大小 + 辅助空间 + 递归栈估算
- 由合作者在排序函数内手动上报

### 2.3 IndexedScore（`stability.h`）

```cpp
struct IndexedScore {
    FileIO::student_score data;
    size_t original_index;         // 排序前的原始位置
};
```

### 2.4 SortSuite（`test_runner.h`）

一个合作者的完整排序函数集合：

```cpp
struct SortSuite {
    const char* name;
    SortFunc<int> int_sort;               // 原始 int 排序
    SortFunc<int> int_optimized;          // 优化 int 排序
    ScoreSortFunc struct_sort;            // 原始结构体排序
    ScoreSortFunc struct_optimized;       // 优化结构体排序
};
```

### 2.5 TestResult（`test_runner.h`）

```cpp
struct TestResult {
    size_t scale;             // 数据规模
    DataConfig config;        // 数据构型
    SortCounters counters;    // 比较/赋值统计
    double time_ms;           // 耗时（毫秒）
    bool stable;              // 是否稳定（仅 SCORE 有效）
    size_t mismatches;        // 与参考归并排序不一致的位数（仅 SCORE 有效）
};
```

---

## 三、稳定性检测机制（修改后）

**不再使用原地 original_index 校验，改为归并参考数组 + 逐位比对**：

1. 加载原始成绩数据 → 包装为 `IndexedScore[]` → 复制一份 `originalCopy`
2. `originalCopy` 用**标准稳定归并排序**（`stableMergeSort`）生成正确的参考序列
3. 另一个副本交给待测算法排序
4. 逐位比对参考序列与待测结果的 `original_index`
5. 统计不一致的位数 → `mismatches`；若 `mismatches == 0` 则 `stable == true`

参考归并排序实现在 `stability.h` 的 `stableMergeSort` 函数中（自底向上迭代版）。

---

## 四、每个合作者的排序函数签名

每个合作者头文件（如 `sort_wmk.h`）声明 4 个函数：

| 函数名 | 签名 | 用途 |
|---|---|---|
| `sort_xxx` | `void(int* arr, size_t n, SortCounters* counters)` | int 数组原始排序 |
| `sort_xxx_optimized` | `void(int* arr, size_t n, SortCounters* counters)` | int 数组优化排序 |
| `sort_xxx_struct` | `void(IndexedScore* arr, size_t n, SortCounters* counters)` | 结构体数组原始排序 |
| `sort_xxx_struct_optimized` | `void(IndexedScore* arr, size_t n, SortCounters* counters)` | 结构体数组优化排序 |

合作者只需**把 stub 函数体替换为真实实现**，并在比较/赋值时递增 `counters->comparisons` 和 `counters->assignments`。

---

## 五、测试函数

| 函数 | 功能 |
|---|---|
| `runAllSuites(suites, count, dataDir)` | ★ 主入口：遍历所有 SortSuite，对每个依次 runSuiteFull |
| `runSuiteFull(suite, dataDir)` | 对单个合作者跑原始版 + 优化版全套测试 |
| `runFullTest(intSort, scoreSort, dataDir)` | 7 个规模 × 4 种 int 构型 + 7 个规模 × score |
| `runApplicabilityTest(intSort, dataDir, scale)` | 同一算法同规模下跑 uniform + normal，对比分布敏感度 |
| `runIntSort(sortFunc, dataDir, scale, config)` | 单次 int 测试 |
| `runScoreSort(sortFunc, dataDir, scale)` | 单次 struct 测试（含稳定性检测） |

---

## 六、main.cpp 当前骨架

```cpp
const std::string DATA_DIR = "data/num/quantity";

int main() {
    SortSuite suites[] = {
        { "wmk", sort_wmk, sort_wmk_optimized, sort_wmk_struct, sort_wmk_struct_optimized },
        { "lzy", sort_lzy, sort_lzy_optimized, sort_lzy_struct, sort_lzy_struct_optimized },
        { "tzy", sort_tzy, sort_tzy_optimized, sort_tzy_struct, sort_tzy_struct_optimized },
        { "ltc", sort_ltc, sort_ltc_optimized, sort_ltc_struct, sort_ltc_struct_optimized },
    };

    runAllSuites(suites, 4, DATA_DIR);
    return 0;
}
```

---

## 七、测试输出示例

```
========================================
  Sort Algorithm Analysis Framework
========================================

############################################################
##  wmk (original)
############################################################

--- Integer Sort Tests ---
   scale      config   comparisons   assignments    time(ms)
------------------------------------------------------------
    1024   ascending          5234         10234       1.234
    1024  descending          6000         12000       1.345
    ...

--- Struct Sort Tests ---
   scale      config   comparisons   assignments    time(ms) stability  mismatches
----------------------------------------------------------------------------------
    1024       score          7234         15345       2.456    stable           0
    ...

=== Applicability test at scale 4096 ===
   scale      config   comparisons   assignments    time(ms)
------------------------------------------------------------
    4096     uniform         24567         48901       5.678
    4096      normal         25123         50123       5.890

Distribution sensitivity: uniform(24567 cmp, 48901 asgn) vs normal(25123 cmp, 50123 asgn)

##  wmk (optimized)
...（同上结构）
##  lzy (original)
...
========================================
  All tests complete.
========================================
```

---

## 八、数据构型枚举

| DataConfig | 含义 | 测试数据类型 |
|---|---|---|
| `ASCENDING` | 正序 1..N | int |
| `DESCENDING` | 逆序 N..1 | int |
| `UNIFORM` | 均匀分布 | int |
| `NORMAL` | 正态分布 | int |
| `SCORE` | 学生成绩结构体 | IndexedScore |

---

## 九、与 v1 的主要变更

1. **稳定性检测重写**：不再用 `original_index` 内联校验，改为标准归并排序生成参考数组 + 逐位比对 mismatches
2. **新增 4 个合作者头文件**：`src/sorts/sort_{wmk,lzy,tzy,ltc}.h`，每人 4 个函数接口（原始/优化 × int/struct）
3. **新增 SortSuite 循环测试**：`runAllSuites` 遍历所有合作者依次测试，无需手动逐个调用
4. **TestResult 字段调整**：`displaced` → `mismatches`（因稳定性检测逻辑变更）
