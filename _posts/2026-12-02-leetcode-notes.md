---
title: 力扣刷题记录
date: 2026-12-02 00:00:00 +0800
categories: [刷题笔记, LeetCode]
tags: [LeetCode, C语言, 数组, 字符串, 双指针, 排序]
description: 记录力扣数组、双指针与字符串相关题目的原始要求及带注释 C 语言作答。
toc: true
comments: false
---

这篇记录按作答顺序整理力扣题目。下文保留力扣中文题面中的文字、示例和约束，代码保留本次作答逻辑，只补充注释和必要的空行。

<div class="article-tags">
  <span class="article-tags-label">标签：</span>
{% for tag in page.tags %}
  <a
    class="article-tag"
    href="{{ site.baseurl }}/tags/{{ tag | slugify | url_encode }}/"
    title="查看标签 {{ tag }} 的相关文章"
  >{{ tag }}</a>
{% endfor %}
</div>

## 题目索引

| 作答顺序 | 力扣题号 | 题目             | 难度 | 主要方法         |
| -------- | -------- | ---------------- | ---- | ---------------- |
| 01       | 1        | 两数之和         | 简单 | 枚举             |
| 02       | 15       | 三数之和         | 中等 | 排序、双指针     |
| 03       | 118      | 杨辉三角         | 简单 | 逐行构造         |
| 04       | 18       | 四数之和         | 中等 | 排序、双指针     |
| 05       | 16       | 最接近的三数之和 | 中等 | 排序、双指针     |
| 06       | 125      | 验证回文串       | 简单 | 双指针、字符判断 |
| 07       | 11       | 盛最多水的容器   | 中等 | 双指针           |
| 08       | 5        | 最长回文子串     | 中等 | 中心扩展         |

## 01. 力扣 1：两数之和

**题号：** 1  
**题目：** 两数之和  
**难度：** 简单

### 题目要求

<p>给定一个整数数组 <code>nums</code>&nbsp;和一个整数目标值 <code>target</code>，请你在该数组中找出 <strong>和为目标值 </strong><em><code>target</code></em>&nbsp; 的那&nbsp;<strong>两个</strong>&nbsp;整数，并返回它们的数组下标。</p>

<p>你可以假设每种输入只会对应一个答案，并且你不能使用两次相同的元素。</p>

<p>你可以按任意顺序返回答案。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [2,7,11,15], target = 9
<strong>输出：</strong>[0,1]
<strong>解释：</strong>因为 nums[0] + nums[1] == 9 ，返回 [0, 1] 。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [3,2,4], target = 6
<strong>输出：</strong>[1,2]
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>nums = [3,3], target = 6
<strong>输出：</strong>[0,1]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>2 &lt;= nums.length &lt;= 10<sup>4</sup></code></li>
	<li><code>-10<sup>9</sup> &lt;= nums[i] &lt;= 10<sup>9</sup></code></li>
	<li><code>-10<sup>9</sup> &lt;= target &lt;= 10<sup>9</sup></code></li>
	<li><strong>只会存在一个有效答案</strong></li>
</ul>

<p>&nbsp;</p>

<p><strong>进阶：</strong>你可以想出一个时间复杂度小于 <code>O(n<sup>2</sup>)</code> 的算法吗？</p>

### 我的作答

```c
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    int i, j;

    // 题目保证有解，返回结果固定包含两个下标，
    // 因此先申请两个 int 的空间供调用者接收答案。
    int* result = (int*)malloc(2 * sizeof(int));

    // 固定第一个下标 i，再用 j 枚举它后面的所有元素。
    // j 从 i + 1 开始，保证同一个元素不会被重复使用。
    for (i = 0; i < numsSize; i++)
    {
        for (j = i + 1; j < numsSize; j++)
        {
            // 找到和等于 target 的两个数，记录它们在原数组中的下标。
            if (nums[i] + nums[j] == target)
            {
                result[0] = i;
                result[1] = j;
                *returnSize = 2;
                return result;
            }
        }
    }

    // 按照题目约束一定会在循环中返回；
    // 这里保留兜底分支，表示没有找到合法答案。
    return NULL;
}
```

### 复杂度分析

- 时间复杂度：`O(n²)`。外层和内层循环枚举所有可能的下标组合。
- 空间复杂度：`O(1)`。除固定包含两个下标的返回数组外，只使用了常数个额外变量。

## 02. 力扣 15：三数之和

**题号：** 15  
**题目：** 三数之和  
**难度：** 中等

### 题目要求

<p>给你一个整数数组 <code>nums</code> ，判断是否存在三元组 <code>[nums[i], nums[j], nums[k]]</code> 满足 <code>i != j</code>、<code>i != k</code> 且 <code>j != k</code> ，同时还满足 <code>nums[i] + nums[j] + nums[k] == 0</code> 。请你返回所有和为 <code>0</code> 且不重复的三元组。</p>

<p><strong>注意：</strong>答案中不可以包含重复的三元组。</p>

<p>&nbsp;</p>

<p>&nbsp;</p>

<p><strong>示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [-1,0,1,2,-1,-4]
<strong>输出：</strong>[[-1,-1,2],[-1,0,1]]
<strong>解释：</strong>
nums[0] + nums[1] + nums[2] = (-1) + 0 + 1 = 0 。
nums[1] + nums[2] + nums[4] = 0 + 1 + (-1) = 0 。
nums[0] + nums[3] + nums[4] = (-1) + 2 + (-1) = 0 。
不同的三元组是 [-1,0,1] 和 [-1,-1,2] 。
注意，输出的顺序和三元组的顺序并不重要。
</pre>

<p><strong>示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [0,1,1]
<strong>输出：</strong>[]
<strong>解释：</strong>唯一可能的三元组和不为 0 。
</pre>

<p><strong>示例 3：</strong></p>

<pre>
<strong>输入：</strong>nums = [0,0,0]
<strong>输出：</strong>[[0,0,0]]
<strong>解释：</strong>唯一可能的三元组和为 0 。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>3 &lt;= nums.length &lt;= 3000</code></li>
	<li><code>-10<sup>5</sup> &lt;= nums[i] &lt;= 10<sup>5</sup></code></li>
</ul>

### 我的作答

```c
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int cmp(const void* a, const void* b)
{
    // qsort 的元素参数是 void*，这里先转回 int* 再读取数值。
    int x = *(int*)a;
    int y = *(int*)b;

    // 返回正数表示 x 应排在 y 后，返回负数表示 x 应排在 y 前。
    // 使用相减的符号形式可以避免 x - y 溢出。
    return (x > y) - (x < y);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    // 先排序，之后才能用双指针向中间收缩，并方便跳过重复答案。
    qsort(nums, numsSize, sizeof(int), cmp);
    *returnSize = 0;

    // 少于三个元素时不可能组成三元组。
    if (numsSize < 3)
        return NULL;

    int i, left, right;

    // 这版作答沿用较宽松的预分配方式：
    // 用 numsSize * numsSize 为所有可能的三元组预留外层指针。
    int** result = (int**)malloc(numsSize * numsSize * sizeof(int*));

    // 每个合法答案固定包含三个整数，每个三元组的列宽都记为 3。
    *returnColumnSizes = (int*)malloc(numsSize * numsSize * sizeof(int));

    // i 固定三元组中最左侧的数，后两个数由 left、right 双指针寻找。
    for (i = 0; i < numsSize - 2; i++)
    {
        // 数组已升序排列，i 对应的数大于 0 后，
        // 后面两个数都不小于它，三者之和不可能再等于 0。
        if (nums[i] > 0)
            break;

        // 跳过重复的第一个数，避免生成重复三元组。
        if (i > 0 && nums[i] == nums[i - 1])
            continue;

        // 在 i 右侧的区间中寻找另外两个数。
        left = i + 1;
        right = numsSize - 1;

        while (left < right)
        {
            int sum = nums[i] + nums[left] + nums[right];

            // 当前和小于 0，需要增大和，因此把左指针向右移。
            if (sum < 0)
                left++;

            // 当前和大于 0，需要减小和，因此把右指针向左移。
            else if (sum > 0)
                right--;

            else
            {
                // 找到一组答案，为这个三元组申请三个 int 的空间。
                result[*returnSize] = (int*)malloc(sizeof(int) * 3);
                result[*returnSize][0] = nums[i];
                result[*returnSize][1] = nums[left];
                result[*returnSize][2] = nums[right];

                // 当前三元组固定有三列，并增加已找到答案的数量。
                (*returnColumnSizes)[*returnSize] = 3;
                (*returnSize)++;

                // 跳过与当前 left 相同的第二个数。
                while (left < right && nums[left] == nums[left + 1])
                    left++;

                // 跳过与当前 right 相同的第三个数。
                while (left < right && nums[right] == nums[right - 1])
                    right--;

                // 当前组合已经记录，左右指针同时向内移动，继续寻找下一组。
                left++;
                right--;
            }
        }
    }

    return result;
}
```

### 复杂度分析

- 时间复杂度：`O(n²)`。排序需要 `O(n log n)`，外层固定第一个数，内层双指针整体扫描一遍剩余区间，总计为 `O(n²)`。
- 空间复杂度：除返回结果外，双指针搜索只使用 `O(1)` 个额外变量；本实现额外预分配了 `O(n²)` 个结果指针和列宽数据。

## 03. 力扣 118：杨辉三角

**题号：** 118  
**题目：** 杨辉三角  
**难度：** 简单

### 题目要求

<p>给定一个非负整数&nbsp;<code>numRows</code>。</p>

<p>返回「杨辉三角」的前&nbsp;<code>numRows</code>&nbsp;行。</p>

<p>在<strong>「杨辉三角」</strong>中，每个数是它左上方和右上方的数的和。</p>

<p><img alt="" src="https://pic.leetcode.cn/1626927345-DZmfxB-PascalTriangleAnimated2.gif" /></p>

<p>&nbsp;</p>

<p><strong>示例 1:</strong></p>

<pre>
<strong>输入:</strong> numRows = 5
<strong>输出:</strong> [[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]
</pre>

<p><strong>示例&nbsp;2:</strong></p>

<pre>
<strong>输入:</strong> numRows = 1
<strong>输出:</strong> [[1]]
</pre>

<p>&nbsp;</p>

<p><strong>提示:</strong></p>

<ul>
	<li><code>1 &lt;= numRows &lt;= 30</code></li>
</ul>

### 我的作答

```c
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** generate(int numRows, int* returnSize, int** returnColumnSizes) {
    // 返回结果一共有 numRows 行。
    *returnSize = numRows;

    // 保存每一行包含多少个元素；第 i 行共有 i + 1 个元素。
    *returnColumnSizes = (int*)malloc(sizeof(int) * numRows);

    // 外层数组保存每一行的首地址。
    int** result = (int**)malloc(sizeof(int*) * numRows);

    for (int i = 0; i < numRows; i++)
    {
        int len = i + 1;

        // 为当前行申请 len 个 int，并记录当前行的列数。
        result[i] = (int*)malloc(sizeof(int) * len);
        (*returnColumnSizes)[i] = len;

        // 杨辉三角每一行的第一个数和最后一个数都是 1。
        result[i][0] = 1;
        result[i][i] = 1;

        // 中间位置由上一行相邻的两个数相加得到：
        // result[i][j] = result[i - 1][j - 1] + result[i - 1][j]。
        for (int j = 1; j < i; j++)
        {
            result[i][j] = result[i - 1][j - 1] + result[i - 1][j];
        }
    }

    return result;
}
```

### 复杂度分析

- 时间复杂度：`O(numRows²)`。第 `i` 行需要处理 `i` 个位置，总处理元素数量为 `1 + 2 + ... + numRows`。
- 空间复杂度：`O(numRows²)`。返回结果需要保存整个杨辉三角；逐行计算过程本身只使用常数个额外变量。

## 04. 力扣 18：四数之和

**题号：** 18<br>
**题目：** 四数之和<br>
**难度：** 中等

### 题目要求

<p>给你一个由 <code>n</code> 个整数组成的数组&nbsp;<code>nums</code> ，和一个目标值 <code>target</code> 。请你找出并返回满足下述全部条件且<strong>不重复</strong>的四元组&nbsp;<code>[nums[a], nums[b], nums[c], nums[d]]</code>&nbsp;（若两个四元组元素一一对应，则认为两个四元组重复）：</p>

<ul>
	<li><code>0 &lt;= a, b, c, d&nbsp;&lt; n</code></li>
	<li><code>a</code>、<code>b</code>、<code>c</code> 和 <code>d</code> <strong>互不相同</strong></li>
	<li><code>nums[a] + nums[b] + nums[c] + nums[d] == target</code></li>
</ul>

<p>你可以按 <strong>任意顺序</strong> 返回答案 。</p>

<p>&nbsp;</p>

<p><strong>示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [1,0,-1,0,-2,2], target = 0
<strong>输出：</strong>[[-2,-1,1,2],[-2,0,0,2],[-1,0,0,1]]
</pre>

<p><strong>示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [2,2,2,2,2], target = 8
<strong>输出：</strong>[[2,2,2,2]]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 200</code></li>
	<li><code>-10<sup>9</sup> &lt;= nums[i] &lt;= 10<sup>9</sup></code></li>
	<li><code>-10<sup>9</sup> &lt;= target &lt;= 10<sup>9</sup></code></li>
</ul>

### 我的作答

```c
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int cmp(const void* a, const void* b)
{
    // qsort 传入的是 void*，先转换回 int* 再读取待比较的数值。
    int x = *(int*)a;
    int y = *(int*)b;

    // 返回正数表示 x 排在 y 后，返回负数表示 x 排在 y 前。
    // 不直接使用 x - y，可以避免两个大整数相减造成溢出。
    return (x > y) - (x < y);
}

int** fourSum(int* nums, int numsSize, int target, int* returnSize, int** returnColumnSizes) {
    // 当前还没有找到任何四元组。
    *returnSize = 0;

    // 少于四个元素时不可能构成四元组。
    if (numsSize < 4)
        return NULL;

    // 排序后可以利用双指针搜索，并跳过相邻的重复元素。
    qsort(nums, numsSize, sizeof(int), cmp);

    // 沿用本次作答中较宽松的预分配方式，为所有可能答案预留指针空间。
    int** result = (int**)malloc(sizeof(int*) * numsSize * numsSize * numsSize);
    *returnColumnSizes = (int*)malloc(sizeof(int) * numsSize * numsSize * numsSize);

    int i, j;

    // i、j 固定四元组中的前两个数，left、right 再寻找后两个数。
    for (i = 0; i < numsSize - 3; i++)
    {
        // 当前 i 能组成的最小四数之和已经超过 target，后续只会更大。
        if ((long long)nums[i] + nums[i + 1] + nums[i + 2] + nums[i + 3] > target)
            break;

        // 固定 i 时，即使选择最大的三个数也无法达到 target，
        // 说明这个 i 不可能产生答案，直接检查下一个 i。
        if ((long long)nums[i] + nums[numsSize - 1] + nums[numsSize - 2] + nums[numsSize - 3] < target)
            continue;

        // 跳过重复的第一个数，避免得到重复四元组。
        if (i > 0 && nums[i] == nums[i - 1])
            continue;

        for (j = i + 1; j < numsSize - 2; j++)
        {
            // 固定 i、j 能组成的最小四数之和已经超过 target。
            if ((long long)nums[i] + nums[j] + nums[j + 1] + nums[j + 2] > target)
                break;

            // 固定 i、j 时，即使选择最大的两个数也无法达到 target。
            if ((long long)nums[i] + nums[j] + nums[numsSize - 1] + nums[numsSize - 2] < target)
                continue;

            // 跳过重复的第二个数。
            if (j > i + 1 && nums[j] == nums[j - 1])
                continue;

            // 在前两个数之后的区间中，用双指针寻找剩余两个数。
            int left = j + 1;
            int right = numsSize - 1;

            while (left < right)
            {
                // 四数之和可能超过 int 范围，因此使用 long long 保存。
                long long sum = (long long)nums[i] + nums[j] + nums[left] + nums[right];

                // 当前和偏小，右移左指针增大和。
                if (sum < target)
                    left++;

                // 当前和偏大，左移右指针减小和。
                else if (sum > target)
                    right--;

                else
                {
                    // 找到一组答案，每个四元组固定需要四个 int。
                    result[*returnSize] = (int*)malloc(sizeof(int) * 4);
                    result[*returnSize][0] = nums[i];
                    result[*returnSize][1] = nums[j];
                    result[*returnSize][2] = nums[left];
                    result[*returnSize][3] = nums[right];

                    // 记录当前答案的长度，并增加答案数量。
                    (*returnColumnSizes)[*returnSize] = 4;
                    (*returnSize)++;

                    // 跳过与当前 left 相同的元素，避免重复四元组。
                    while (left < right && nums[left] == nums[left + 1])
                        left++;

                    // 跳过与当前 right 相同的元素，避免重复四元组。
                    while (left < right && nums[right] == nums[right - 1])
                        right--;

                    // 当前组合已经记录，两个指针同时向中间移动。
                    left++;
                    right--;
                }
            }
        }
    }

    return result;
}
```

### 复杂度分析

- 时间复杂度：`O(n³)`。排序需要 `O(n log n)`，固定前两个数后使用双指针扫描剩余区间，三重循环总计为 `O(n³)`。
- 空间复杂度：双指针搜索只使用 `O(1)` 个额外变量；返回结果最坏为 `O(n³)`，本实现也按该规模进行了预分配。

## 05. 力扣 16：最接近的三数之和

**题号：** 16<br>
**题目：** 最接近的三数之和<br>
**难度：** 中等

### 题目要求

<p>给定一个长度为 <code>n</code> 的整数数组&nbsp;<code>nums</code>&nbsp;和 一个目标值&nbsp;<code>target</code>。请你从 <code>nums</code> 中选出三个整数，使它们的和与&nbsp;<code>target</code>&nbsp;最接近。</p>

<p>返回这三个数的和。</p>

<p>假定每组输入只存在恰好一个解。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [-1,2,1,-4], target = 1
<strong>输出：</strong>2
<strong>解释：</strong>与 target 最接近的和是 2 (-1 + 2 + 1 = 2)。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [0,0,0], target = 1
<strong>输出：</strong>0
<strong>解释：</strong>与 target 最接近的和是 0 (0 + 0 + 0 = 0)。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>3 &lt;= nums.length &lt;= 1000</code></li>
	<li><code>-1000 &lt;= nums[i] &lt;= 1000</code></li>
	<li><code>-10<sup>4</sup> &lt;= target &lt;= 10<sup>4</sup></code></li>
</ul>

### 思路

先对数组排序，再固定第一个数 `nums[i]`，用 `left` 和 `right` 在右侧区间寻找另外两个数。每次用当前三数之和与 `target` 的差值绝对值更新答案；若当前和小于目标值就右移 `left`，否则左移 `right`。外层跳过重复的第一个数，避免重复检查相同组合。

### 我的作答

```c
int cmp(const void* a, const void* b)
{
    // qsort 传入的是 void*，先转回 int* 再读取待比较的数值。
    int x = *(int*)a;
    int y = *(int*)b;

    // 返回值的符号决定排列先后，相减形式可能溢出，因此比较大小。
    return (x > y) - (x < y);
}

int threeSumClosest(int* nums, int numsSize, int target) {
    // 排序后，三数之和会随左右指针移动而单调变化。
    qsort(nums, numsSize, sizeof(int), cmp);

    // 题目保证至少有三个数，先用前三个数的和作为初始答案。
    int i, result = nums[0] + nums[1] + nums[2];

    // 固定三元组中最左侧的数，给双指针留出两个位置。
    for (i = 0; i < numsSize - 2; i++)
    {
        int left = i + 1;
        int right = numsSize - 1;

        // 相同的第一个数会产生重复组合，直接跳过。
        if (i > 0 && nums[i] == nums[i - 1])
            continue;

        while (left < right)
        {
            int sum = nums[i] + nums[left] + nums[right];

            // 当前和与 target 的差距更小，就更新当前最优答案。
            if (abs(sum - target) < abs(result - target))
                result = sum;

            // 已经精确命中目标值，不可能得到更接近的和。
            if (sum == target)
                return sum;

            // 当前和偏小，右移左指针尝试增大。
            else if (sum < target)
                left++;

            // 当前和偏大，左移右指针尝试减小。
            else
                right--;
        }
    }

    return result;
}
```

### 复杂度分析

- 时间复杂度：`O(n²)`。排序需要 `O(n log n)`，外层固定一个数，内层双指针最多扫描一遍剩余区间。
- 空间复杂度：`O(1)`。除排序内部可能使用的栈空间外，只使用常数个额外变量。

## 06. 力扣 125：验证回文串

**题号：** 125<br>
**题目：** 验证回文串<br>
**难度：** 简单

### 题目要求

<p>如果在将所有大写字符转换为小写字符、并移除所有非字母数字字符之后，短语正着读和反着读都一样。则可以认为该短语是一个 <strong>回文串</strong> 。</p>

<p>字母和数字都属于字母数字字符。</p>

<p>给你一个字符串 <code>s</code>，如果它是 <strong>回文串</strong> ，返回 <code>true</code> ；否则，返回 <code>false</code> 。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>s = "A man, a plan, a canal: Panama"
<strong>输出：</strong>true
<strong>解释：</strong>"amanaplanacanalpanama" 是回文串。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>s = "race a car"
<strong>输出：</strong>false
<strong>解释：</strong>"raceacar" 不是回文串。
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>s = " "
<strong>输出：</strong>true
<strong>解释：</strong>在移除除字母数字字符之后，s 是空字符串 "" 。由于空字符串正着反着读都一样，所以是回文串。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= s.length &lt;= 2 * 10<sup>5</sup></code></li>
	<li><code>s</code> 仅由可打印的 ASCII 字符组成</li>
</ul>

### 思路

在字符串首尾各放一个指针。遇到非字母数字字符时只移动对应指针；两个指针都指向有效字符后，统一转成小写再比较。若出现不同字符则立即返回 `false`，否则继续向中间收缩，直到两个指针相遇。

### 我的作答

```c
bool isPalindrome(char* s) {
    // left、right 分别从字符串首尾向中间移动。
    int left = 0;
    int right = strlen(s) - 1;

    while (left < right)
    {
        // 左侧不是字母或数字时跳过它。
        if (!isalnum(s[left]))
        {
            left++;
            continue;
        }

        // 右侧不是字母或数字时跳过它。
        if (!isalnum(s[right]))
        {
            right--;
            continue;
        }

        // 有效字符需要忽略大小写后再比较。
        if (tolower(s[left]) != tolower(s[right]))
        {
            return false;
        }
        else
        {
            // 当前首尾字符相同，两个指针继续向中间移动。
            left++;
            right--;
        }
    }

    return true;
}
```

### 复杂度分析

- 时间复杂度：`O(n)`。`left` 和 `right` 合计最多遍历字符串一次。
- 空间复杂度：`O(1)`。只使用两个下标变量，没有创建过滤后的新字符串。

## 07. 力扣 11：盛最多水的容器

**题号：** 11<br>
**题目：** 盛最多水的容器<br>
**难度：** 中等

### 题目要求

<p>给定一个长度为 <code>n</code> 的整数数组&nbsp;<code>height</code>&nbsp;。有&nbsp;<code>n</code>&nbsp;条垂线，第 <code>i</code> 条线的两个端点是&nbsp;<code>(i, 0)</code>&nbsp;和&nbsp;<code>(i, height[i])</code>&nbsp;。</p>

<p>找出其中的两条线，使得它们与&nbsp;<code>x</code>&nbsp;轴共同构成的容器可以容纳最多的水。</p>

<p>返回容器可以储存的最大水量。</p>

<p><strong>说明：</strong>你不能倾斜容器。</p>

<p>&nbsp;</p>

<figure>
  <img
    src="/assets/img/posts/container-with-most-water.jpg"
    alt="盛最多水的容器示例：数组为 1、8、6、2、5、4、8、3、7，选中下标 1 和 8 时最大容水量为 49"
    loading="lazy"
  >
  <figcaption>图：选择下标 1 和 8 的两条线时，容水量为 7 × 7 = 49。</figcaption>
</figure>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>[1,8,6,2,5,4,8,3,7]
<strong>输出：</strong>49
<strong>解释：</strong>图中垂直线代表输入数组 [1,8,6,2,5,4,8,3,7]。在此情况下，容器能够容纳水（表示为蓝色部分）的最大值为 49。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>height = [1,1]
<strong>输出：</strong>1
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>n == height.length</code></li>
	<li><code>2 &lt;= n &lt;= 10<sup>5</sup></code></li>
	<li><code>0 &lt;= height[i] &lt;= 10<sup>4</sup></code></li>
</ul>

### 思路

容器容量由左右两条线之间的距离和较短高度共同决定。初始时选择最左、最右两条线，此时宽度最大；之后每次只移动较短的一条线。因为保留短边并缩小宽度不可能得到更大的容量，而移动短边才有机会遇到更高的线。

### 我的作答

```c
int maxArea(int* height, int heightSize) {
    // maxS 保存当前最大容量，初始化为 0 才能正确比较第一次面积。
    int maxS = 0;
    int left = 0;
    int right = heightSize - 1;

    while (left < right)
    {
        // 两条线的距离是容器宽度，较短的一条线决定有效高度。
        int width = right - left;
        int minHeight = height[left] < height[right] ? height[left] : height[right];

        // 当前面积为 width * minHeight，发现更大容量时更新答案。
        if (maxS < width * minHeight)
            maxS = width * minHeight;

        // 移动较短的一条线，才可能把有效高度变得更大。
        if (height[left] < height[right])
            left++;
        else
            right--;
    }

    return maxS;
}
```

### 复杂度分析

- 时间复杂度：`O(n)`。左右指针合计最多移动 `n - 1` 次。
- 空间复杂度：`O(1)`。只保存当前容量、两个指针和临时计算结果。

## 08. 力扣 5：最长回文子串

**题号：** 5<br>
**题目：** 最长回文子串<br>
**难度：** 中等

### 题目要求

<p>给你一个字符串 <code>s</code>，找到 <code>s</code> 中最长的 <strong>回文子串</strong>。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>s = "babad"
<strong>输出：</strong>"bab"
<strong>解释：</strong>"aba" 同样是符合题意的答案。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>s = "cbbd"
<strong>输出：</strong>"bb"
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= s.length &lt;= 1000</code></li>
	<li><code>s</code> 仅由数字和英文字母组成</li>
</ul>

### 思路

回文串一定有一个中心，并且中心可能是单个字符，也可能是两个相同字符之间的位置。依次把每个字符作为奇数长度回文的中心，把每对相邻字符作为偶数长度回文的中心，向两边扩展，更新最长回文的起点和长度。最后按照记录的范围申请空间并复制结果。

### 我的作答

```c
char* longestPalindrome(char* s) {
    int start = 0;
    int length = 1;
    int i;

    for (i = 0; i < strlen(s); i++)
    {
        // 第一种情况：以 i 为中心，寻找奇数长度回文。
        int left = i;
        int right = i;
        while (left >= 0 && right < strlen(s) && s[left] == s[right])
        {
            left--;
            right++;
        }

        // 循环退出时，[left + 1, right - 1] 是当前回文区间。
        if (right - left - 1 > length)
        {
            length = right - left - 1;
            start = left + 1;
        }

        // 第二种情况：以 i、i + 1 之间为中心，寻找偶数长度回文。
        left = i;
        right = i + 1;
        while (left >= 0 && right < strlen(s) && s[left] == s[right])
        {
            left--;
            right++;
        }

        // 同样用扩展后的边界计算长度，并记录更优起点。
        if (right - left - 1 > length)
        {
            length = right - left - 1;
            start = left + 1;
        }
    }

    // 为最长回文子串和末尾的 '\0' 申请空间。
    char* result = (char*)malloc(sizeof(char) * length + 1);

    // 复制记录区间中的字符，并手动补上字符串结束符。
    strncpy(result, s + start, length);
    result[length] = '\0';

    return result;
}
```

### 复杂度分析

- 时间复杂度：`O(n²)`。共有 `2n - 1` 个中心，每次扩展最坏扫描 `O(n)` 个字符。
- 空间复杂度：`O(1)`。除长度为 `O(n)` 的返回字符串外，只使用常数个额外变量。
