---
title: 力扣刷题记录
date: 2026-12-02 00:00:00 +0800
categories: [刷题笔记, LeetCode]
tags: [LeetCode, C语言, 数组, 双指针, 动态规划]
description: 记录力扣第 1、15、118 题的原始题目要求与带注释 C 语言作答。
toc: true
comments: false
---

这篇记录收录力扣第 1、15、118 题，按本次实际作答顺序排列。下文保留力扣中文题面中的文字、示例和约束，代码保留本次作答逻辑，只补充注释和必要的空行。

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

| 作答顺序 | 力扣题号 | 题目 | 难度 | 主要方法 |
| --- | --- | --- | --- | --- |
| 01 | 1 | 两数之和 | 简单 | 枚举 |
| 02 | 15 | 三数之和 | 中等 | 排序、双指针 |
| 03 | 118 | 杨辉三角 | 简单 | 逐行构造 |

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
