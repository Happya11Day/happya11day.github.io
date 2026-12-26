---
title: 力扣刷题记录
date: 2026-12-02 00:00:00 +0800
categories: [刷题笔记, LeetCode]
tags: [LeetCode, C语言, 数组, 字符串, 双指针, 链表]
description: 记录力扣简单、中等、困难题目的原始要求、解题思路及带注释 C 语言作答。
toc: true
comments: false
---

这篇记录按“简单、中等、困难”分组整理力扣题目，组内保持原有作答顺序。下文保留力扣中文题面中的文字、示例和约束，代码保留本次作答逻辑，只补充注释和必要的空行。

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

> 编号规则：全篇按“简单、中等、困难”分组，编号跨分组连续；组内保持原有作答顺序。

### 简单

1. [01. 力扣 1：两数之和](#leetcode-1)
2. [02. 力扣 118：杨辉三角](#leetcode-118)
3. [03. 力扣 125：验证回文串](#leetcode-125)
4. [04. 力扣 26：删除有序数组中的重复项](#leetcode-26)
5. [05. 力扣 27：移除元素](#leetcode-27)
6. [06. 力扣 28：找出字符串中第一个匹配项的下标](#leetcode-28)
7. [07. 力扣 1961：检查字符串是否为数组前缀](#leetcode-1961)
8. [08. 力扣 3536：两个数字的最大乘积](#leetcode-3536)
9. [09. 力扣 3545：不同字符数量最多为 K 时的最少删除数](#leetcode-3545)
10. [10. 力扣 141：环形链表](#leetcode-141)
11. [11. 力扣 3842：切换打开灯泡](#leetcode-3842)

#### <span id="leetcode-1"></span>01. 力扣 1：两数之和

**题号：** 1  
**题目：** 两数之和  
**难度：** 简单

##### 题目要求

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

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(n²)`。外层和内层循环枚举所有可能的下标组合。
- 空间复杂度：`O(1)`。除固定包含两个下标的返回数组外，只使用了常数个额外变量。

#### <span id="leetcode-118"></span>02. 力扣 118：杨辉三角

**题号：** 118  
**题目：** 杨辉三角  
**难度：** 简单

##### 题目要求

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

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(numRows²)`。第 `i` 行需要处理 `i` 个位置，总处理元素数量为 `1 + 2 + ... + numRows`。
- 空间复杂度：`O(numRows²)`。返回结果需要保存整个杨辉三角；逐行计算过程本身只使用常数个额外变量。

#### <span id="leetcode-125"></span>03. 力扣 125：验证回文串

**题号：** 125<br>
**题目：** 验证回文串<br>
**难度：** 简单

##### 题目要求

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

##### 思路

在字符串首尾各放一个指针。遇到非字母数字字符时只移动对应指针；两个指针都指向有效字符后，统一转成小写再比较。若出现不同字符则立即返回 `false`，否则继续向中间收缩，直到两个指针相遇。

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(n)`。`left` 和 `right` 合计最多遍历字符串一次。
- 空间复杂度：`O(1)`。只使用两个下标变量，没有创建过滤后的新字符串。

---

#### <span id="leetcode-26"></span>04. 力扣 26：删除有序数组中的重复项

**题号：** 26<br>
**题目：** 删除有序数组中的重复项<br>
**难度：** 简单

##### 题目要求

<p>给你一个 <strong>非严格递增排列</strong> 的数组 <code>nums</code> ，请你 <strong>原地</strong> 删除重复出现的元素，使每个元素 <strong>只出现一次</strong> ，返回删除后数组的新长度。元素的 <strong>相对顺序</strong> 应该保持 <strong>一致</strong> 。然后返回 <code>nums</code> 中唯一元素的个数。</p>

<p>考虑 <code>nums</code> 的唯一元素的数量为 <code>k</code> ，你需要做以下事情确保你的题解可以被通过：</p>

<ul>
	<li>更改数组 <code>nums</code> ，使 <code>nums</code> 的前 <code>k</code> 个元素包含唯一元素，并按照它们最初在 <code>nums</code> 中出现的顺序排列。 <code>nums</code> 的其余元素与 <code>nums</code> 的大小不重要。</li>
	<li>返回 <code>k</code> 。</li>
</ul>

<p><strong>判题标准：</strong></p>

<p>系统会用下面的代码来测试你的题解：</p>

```c
int nums[] = {...}; // 输入数组
int expectedNums[] = {...}; // 长度正确的期望答案

int k = removeDuplicates(nums); // 调用

assert k == expectedNums.length;
for (int i = 0; i < k; i++)
{
    assert nums[i] == expectedNums[i];
}
```

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [1,1,2]
<strong>输出：</strong>2, nums = [1,2,_]
<strong>解释：</strong>函数应该返回新的长度 2，并且原数组 nums 的前两个元素被修改为 1, 2。不需要考虑数组中超出新长度后面的元素。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [0,0,1,1,1,2,2,3,3,4]
<strong>输出：</strong>5, nums = [0,1,2,3,4,_,_,_,_,_]
<strong>解释：</strong>函数应该返回新的长度 5，并且原数组 nums 的前五个元素被修改为 0, 1, 2, 3, 4。不需要考虑数组中超出新长度后面的元素。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 3 * 10<sup>4</sup></code></li>
	<li><code>-100 &lt;= nums[i] &lt;= 100</code></li>
	<li><code>nums</code> 已按 <strong>非严格递增</strong> 排列</li>
</ul>

##### 思路

数组已经有序，因此重复元素一定相邻。`fast` 扫描整个数组，`slow` 指向下一个不同元素应写入的位置；每当发现新值，就把它写回 `nums[slow]`，并让 `slow` 后移。

##### 我的作答

```c
int removeDuplicates(int* nums, int numsSize) {
    // 第一个元素一定保留，slow 同时表示当前去重后的长度。
    int fast = 1;
    int slow = 1;

    for (fast = 1; fast <= numsSize - 1; fast++)
    {
        // 有序数组中，只有与前一个元素不同才是首次出现的新值。
        if (nums[fast] != nums[fast - 1])
        {
            nums[slow] = nums[fast];
            slow++;
        }
    }

    return slow;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。`fast` 只从左到右扫描数组一次。
- 空间复杂度：`O(1)`。直接在原数组上写回结果，没有额外申请数组。

---

#### <span id="leetcode-27"></span>05. 力扣 27：移除元素

**题号：** 27<br>
**题目：** 移除元素<br>
**难度：** 简单

##### 题目要求

<p>给你一个数组 <code>nums</code> 和一个值 <code>val</code>，你需要 <strong>原地</strong> 移除所有数值等于 <code>val</code> 的元素。元素的顺序可能发生改变。然后返回 <code>nums</code> 中与 <code>val</code> 不同的元素的数量。</p>

<p>假设 <code>nums</code> 中不等于 <code>val</code> 的元素数量为 <code>k</code>，要通过此题，您需要执行以下操作：</p>

<ul>
	<li>更改 <code>nums</code> 数组，使 <code>nums</code> 的前 <code>k</code> 个元素包含不等于 <code>val</code> 的元素。 <code>nums</code> 的其余元素和 <code>nums</code> 的大小并不重要。</li>
	<li>返回 <code>k</code>。</li>
</ul>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [3,2,2,3], val = 3
<strong>输出：</strong>2, nums = [2,2,_,_]
<strong>解释：</strong>函数应该返回新的长度 2, 并且 nums 中的前两个元素均为 2。不需要考虑数组中超出新长度后面的元素。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [0,1,2,2,3,0,4,2], val = 2
<strong>输出：</strong>5, nums = [0,1,4,0,3,_,_,_]
<strong>解释：</strong>函数应该返回新的长度 5, 并且 nums 中的前五个元素为 0, 1, 3, 0, 4。注意这五个元素可为任意顺序。不需要考虑数组中超出新长度后面的元素。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>0 &lt;= nums.length &lt;= 100</code></li>
	<li><code>0 &lt;= nums[i] &lt;= 50</code></li>
	<li><code>0 &lt;= val &lt;= 100</code></li>
</ul>

##### 思路

`fast` 负责遍历原数组，`slow` 指向下一个应保留元素的写入位置。当前元素不等于 `val` 时，把它写到 `nums[slow]`，并让 `slow` 后移；最终 `slow` 就是保留元素的个数。

##### 我的作答

```c
int removeElement(int* nums, int numsSize, int val) {
    // fast 扫描原数组，slow 指向下一个保留元素的写入位置。
    int fast = 0;
    int slow = 0;

    for (fast = 0; fast < numsSize; fast++)
    {
        // 只把不需要移除的元素紧凑地写回数组前部。
        if (nums[fast] != val)
        {
            nums[slow] = nums[fast];
            slow++;
        }
    }

    return slow;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。数组只遍历一次。
- 空间复杂度：`O(1)`。所有操作都在原数组上完成。

---

#### <span id="leetcode-28"></span>06. 力扣 28：找出字符串中第一个匹配项的下标

**题号：** 28<br>
**题目：** 找出字符串中第一个匹配项的下标<br>
**难度：** 简单

##### 题目要求

<p>给你两个字符串 <code>haystack</code> 和 <code>needle</code> ，请你在 <code>haystack</code> 字符串中找出 <code>needle</code> 字符串的第一个匹配项的下标（下标从 0 开始）。如果 <code>needle</code> 不是 <code>haystack</code> 的一部分，则返回&nbsp; <code>-1</code><strong> 。</strong></p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>haystack = "sadbutsad", needle = "sad"
<strong>输出：</strong>0
<strong>解释：</strong>"sad" 在下标 0 和 6 处匹配。
<strong>解释：</strong>第一个匹配项的下标是 0 ，所以返回 0 。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>haystack = "leetcode", needle = "leeto"
<strong>输出：</strong>-1
<strong>解释：</strong>"leeto" 没有在 "leetcode" 中出现，所以返回 -1 。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= haystack.length, needle.length &lt;= 10<sup>4</sup></code></li>
	<li><code>haystack</code> 和 <code>needle</code> 仅由小写英文字符组成</li>
</ul>

##### 思路

`fast` 扫描 `haystack`，`slow` 记录当前已经匹配的 `needle` 长度。字符相等时继续匹配；如果完整匹配，则用 `fast - slow + 1` 计算起始下标。匹配中断时把 `fast` 退回本次尝试的起点，再让下一轮从后一个位置重新匹配。

##### 我的作答

```c
int strStr(char* haystack, char* needle) {
    int fast = 0;
    int slow = 0;

    for (fast = 0; fast < strlen(haystack); fast++)
    {
        if (haystack[fast] == needle[slow])
        {
            slow++;

            // needle[slow] 为 '\0' 说明所有字符都已匹配完成。
            if (needle[slow] == '\0')
            {
                return fast - slow + 1;
            }
        }
        else
        {
            // 回到本次匹配的起点，下一轮从起点的后一个位置重新尝试。
            fast = fast - slow;
            slow = 0;
        }
    }

    return -1;
}
```

##### 复杂度分析

- 时间复杂度：最坏为 `O(nm)`，其中 `n` 是 `haystack` 长度，`m` 是 `needle` 长度；匹配失败时可能多次回溯检查。
- 空间复杂度：`O(1)`。只使用两个下标变量。

---

#### <span id="leetcode-1961"></span>07. 力扣 1961：检查字符串是否为数组前缀

**题号：** 1961<br>
**题目：** 检查字符串是否为数组前缀<br>
**难度：** 简单

##### 题目要求

<p>给你一个字符串 <code>s</code> 和一个字符串数组 <code>words</code>，请你判断 <code>s</code> 是否为 <code>words</code> 的 <strong>前缀字符串</strong>。</p>

<p>字符串 <code>s</code> 要成为 <code>words</code> 的 <strong>前缀字符串</strong>，需要满足：<code>s</code> 可以由 <code>words</code> 中的前 <code>k</code>（<code>k</code> 为 <strong>正数</strong>）个字符串按顺序相连得到，且 <code>k</code> 不超过 <code>words.length</code>。</p>

<p>如果 <code>s</code> 是 <code>words</code> 的 <strong>前缀字符串</strong>，返回 <code>true</code>；否则，返回 <code>false</code>。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>s = "iloveleetcode", words = ["i","love","leetcode","apples"]
<strong>输出：</strong>true
<strong>解释：</strong>
s 可以由 "i"、"love" 和 "leetcode" 相连得到。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>s = "iloveleetcode", words = ["apples","i","love","leetcode"]
<strong>输出：</strong>false
<strong>解释：</strong>
数组的前缀相连无法得到 s。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= words.length &lt;= 100</code></li>
	<li><code>1 &lt;= words[i].length &lt;= 20</code></li>
	<li><code>1 &lt;= s.length &lt;= 1000</code></li>
	<li><code>words[i]</code> 和 <code>s</code> 仅由小写英文字母组成</li>
</ul>

##### 思路

按顺序把 `words` 中的字符串与 `s` 的对应位置比较。`m` 记录已经匹配的字符数：若当前单词能够完整放进 `s` 的剩余部分且内容相同，就继续匹配下一个单词；若超出 `s` 或比较失败，立即停止。最后必须同时满足没有比较错误且 `m == len`。

##### 我的作答

```c
bool isPrefixString(char* s, char** words, int wordsSize) {
    int i;
    int result = -1;
    int m = 0;
    int len = strlen(s);

    for (i = 0; i < wordsSize; i++)
    {
        int j = strlen(words[i]);

        // 当前单词必须能完整放进 s 尚未匹配的部分。
        if (m + j <= len)
        {
            // 比较 s[m..m+j-1] 与当前单词。
            result = strncmp(&s[m], words[i], j);
            m += j;

            // 内容不一致后，继续拼接更多单词也无法补救。
            if (result != 0)
                break;
        }
        else
            break;
    }

    // 所有参与比较的单词都匹配，且恰好覆盖整个 s。
    if (result == 0 && m == len)
        return true;
    else
        return false;
}
```

##### 复杂度分析

- 时间复杂度：`O(|s|)`。最多比较 `s` 长度的字符。
- 空间复杂度：`O(1)`。只使用常数个计数和状态变量。

---

#### <span id="leetcode-3536"></span>08. 力扣 3536：两个数字的最大乘积

**题号：** 3536<br>
**题目：** 两个数字的最大乘积<br>
**难度：** 简单

##### 题目要求

<p>给定一个正整数 <code>n</code>。</p>

<p>返回 <strong>任意两位数字</strong> 相乘所得的 <strong>最大</strong> 乘积。</p>

<p><strong>注意：</strong>如果某个数字在 <code>n</code> 中出现多次，你可以多次使用该数字。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>n = 31
<strong>输出：</strong>3
<strong>解释：</strong>
n 的数字是 [3, 1]。
任意两位数字相乘的结果为 3 * 1 = 3。
最大乘积为 3。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>n = 22
<strong>输出：</strong>4
<strong>解释：</strong>
n 的数字是 [2, 2]。
任意两位数字相乘的结果为 2 * 2 = 4。
最大乘积为 4。
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>n = 124
<strong>输出：</strong>8
<strong>解释：</strong>
n 的数字是 [1, 2, 4]。
任意两位数字相乘的结果为 1 * 2 = 2, 1 * 4 = 4, 2 * 4 = 8。
最大乘积为 8。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>10 &lt;= n &lt;= 10<sup>9</sup></code></li>
</ul>

##### 思路

枚举两个不同位置的数字时，乘积最大的组合一定来自数字中最大的两个数位。逐位拆出 `n` 的数字，用 `first` 和 `second` 维护最大与次大数字，重复出现的相同数字也按不同位置正常计入。

##### 我的作答

```c
int maxProduct(int n) {
    int first = 0;
    int second = 0;
    int m = 0;

    while (n > 0)
    {
        m = n % 10;

        // 找到更大的数字后，原来的最大值顺延为次大值。
        if (m > first)
        {
            second = first;
            first = m;
        }
        else if (m > second)
        {
            second = m;
        }

        n /= 10;
    }

    int result = first * second;
    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(log n)`。循环次数等于十进制位数。
- 空间复杂度：`O(1)`。只保存最大和次大的数字。

---

#### <span id="leetcode-3545"></span>09. 力扣 3545：不同字符数量最多为 K 时的最少删除数

**题号：** 3545<br>
**题目：** 不同字符数量最多为 K 时的最少删除数<br>
**难度：** 简单

##### 题目要求

<p>给你一个字符串 <code>s</code>（由小写英文字母组成）和一个整数 <code>k</code>。</p>

<p>你的任务是删除字符串中的一些字符（可以不删除任何字符），使得结果字符串中的 <strong>不同字符数量</strong> 最多为 <code>k</code>。</p>

<p>返回为达到上述目标所需删除的 <strong>最小</strong> 字符数量。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>s = "abc", k = 2
<strong>输出：</strong>1
<strong>解释：</strong>
s 有三个不同的字符：'a'、'b' 和 'c'，每个字符的出现频率为 1。
由于最多只能有 k = 2 个不同字符，需要删除某一个字符的所有出现。
例如，删除所有 'c' 后，结果字符串中的不同字符数最多为 k。因此，答案是 1。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>s = "aabb", k = 2
<strong>输出：</strong>0
<strong>解释：</strong>
s 有两个不同的字符（'a' 和 'b'），它们的出现频率分别为 2 和 2。
由于最多可以有 k = 2 个不同字符，不需要删除任何字符。因此，答案是 0。
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>s = "yyyzz", k = 1
<strong>输出：</strong>2
<strong>解释：</strong>
s 有两个不同的字符（'y' 和 'z'），它们的出现频率分别为 3 和 2。
由于最多只能有 k = 1 个不同字符，需要删除某一个字符的所有出现。
删除所有 'z' 后，结果字符串中的不同字符数最多为 k。因此，答案是 2。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= s.length &lt;= 16</code></li>
	<li><code>1 &lt;= k &lt;= 16</code></li>
	<li><code>s</code> 仅由小写英文字母组成。</li>
</ul>

##### 思路

为了让删除的字符最少，应保留出现次数最多的 `k` 种字符。统计 26 个字母的出现频率并按升序排序，再累加前 `26 - k` 个最低频率；未出现的字母频率为 0，不影响结果。

##### 我的作答

```c
int cmp(const void* a, const void* b)
{
    int x = *(int*)a;
    int y = *(int*)b;
    return (x > y) - (x < y);
}

int minDeletion(char* s, int k) {
    int fre[26] = {0};

    // 统计每种字符出现的次数。
    for (int i = 0; s[i] != '\0'; i++)
    {
        fre[s[i] - 'a']++;
    }

    // 升序排列后，前 26-k 个低频字符是需要删除的种类。
    qsort(fre, 26, sizeof(int), cmp);

    int sum = 0;
    for (int i = 0; i < 26 - k; i++)
    {
        sum += fre[i];
    }

    return sum;
}
```

##### 复杂度分析

- 时间复杂度：`O(|s| + 26 log 26)`，可视为 `O(|s|)`。
- 空间复杂度：`O(1)`。固定使用 26 个频率计数器。

---

#### <span id="leetcode-141"></span>10. 力扣 141：环形链表

**题号：** 141<br>
**题目：** 环形链表<br>
**难度：** 简单

##### 题目要求

<p>给你一个链表的头节点 <code>head</code> ，判断链表中是否有环。</p>

<p>如果链表中有某个节点，可以通过连续跟踪 <code>next</code> 指针再次到达，则链表中存在环。为了表示给定链表中的环，评测系统内部使用整数 <code>pos</code> 来表示链表尾连接到链表中的位置（索引从 0 开始）。<strong>注意：<code>pos</code> 不作为参数进行传递</strong>。仅仅是为了标识链表的实际情况。</p>

<p>如果链表中存在环，则返回 <code>true</code>。否则，返回 <code>false</code>。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="环形链表示例：3 指向 2，2 指向 0，0 指向 -4，-4 再回到 2" src="/assets/img/posts/circular-linked-list.png"></p>

<pre>
<strong>输入：</strong>head = [3,2,0,-4], pos = 1
<strong>输出：</strong>true
<strong>解释：</strong>链表中有一个环，其尾部连接到第二个节点。
</pre>

<p><strong class="example">示例 2：</strong></p>

<p><img alt="环形链表示例：1 指向 2，2 再回到 1" src="/assets/img/posts/circular-linked-list-test2.png"></p>

<pre>
<strong>输入：</strong>head = [1,2], pos = 0
<strong>输出：</strong>true
<strong>解释：</strong>链表中有一个环，其尾部连接到第一个节点。
</pre>

<p><strong class="example">示例 3：</strong></p>

<p><img alt="非环形链表示例：只有一个节点 1" src="/assets/img/posts/circular-linked-list-test3.png"></p>

<pre>
<strong>输入：</strong>head = [1], pos = -1
<strong>输出：</strong>false
<strong>解释：</strong>链表中没有环。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li>链表中节点的数目范围是 <code>[0, 10<sup>4</sup>]</code></li>
	<li><code>-10<sup>5</sup> &lt;= Node.val &lt;= 10<sup>5</sup></code></li>
	<li><code>pos</code> 为 <code>-1</code> 或者链表中的一个 <strong>有效索引</strong>。</li>
</ul>

<p><strong>进阶：</strong>你能用 <code>O(1)</code>（即，常量）内存解决此问题吗？</p>

##### 思路

使用 Floyd 快慢指针：慢指针每次走一步，快指针每次走两步。如果链表有环，快指针最终会在环内追上慢指针；如果快指针走到末尾，则说明没有环。

##### 我的作答

```c
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
bool hasCycle(struct ListNode *head) {
    struct ListNode* fast = head;
    struct ListNode* slow = head;

    // 快指针每次走两步，因此必须保证当前结点和后继结点都存在。
    while (fast != NULL && fast->next != NULL)
    {
        fast = fast->next->next;
        slow = slow->next;

        // 存在环时，快指针会在环内追上慢指针。
        if (fast == slow)
        {
            return true;
        }
    }

    return false;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。每个结点至多被快慢指针访问常数次。
- 空间复杂度：`O(1)`。只使用两个指针。

---

#### <span id="leetcode-3842"></span>11. 力扣 3842：切换打开灯泡

**题号：** 3842<br>
**题目：** 切换打开灯泡<br>
**难度：** 简单

##### 题目要求

<p>给你一个整数数组 <code>bulbs</code>，其中每个元素的取值范围为 1 到 100。</p>

<p>有 100 个电灯泡，按从 1 到 100 编号，初始时所有灯泡均为关闭状态。</p>

<p>对于数组 <code>bulbs</code> 中的每一个元素 <code>bulbs[i]</code>，执行以下操作：</p>

<ul>
	<li>如果第 <code>bulbs[i]</code> 个灯泡当前是关闭状态，将其打开。</li>
	<li>如果第 <code>bulbs[i]</code> 个灯泡当前是打开状态，将其关闭。</li>
</ul>

<p>返回一个整数列表，表示最终处于打开状态的灯泡编号，<strong>按升序排列</strong>。如果没有灯泡是打开的，返回一个空列表。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>bulbs = [100,100]
<strong>输出：</strong>[]
<strong>解释：</strong>
第 bulbs[0] = 100 个灯泡当前是关闭状态，将其打开。
第 bulbs[1] = 100 个灯泡当前是打开状态，将其关闭。
最终，没有灯泡处于打开状态。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= bulbs.length &lt;= 100</code></li>
	<li><code>1 &lt;= bulbs[i] &lt;= 100</code></li>
</ul>

##### 思路

一个灯泡每被操作一次就切换一次状态，因此只需要记录每个编号被操作的次数奇偶性。遍历结束后，从 1 到 100 依次收集奇数次的灯泡，结果天然按升序排列。

##### 我的作答

```c
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    // 最终打开的灯泡数量不会超过 bulbsSize。
    int *result = (int *)malloc(sizeof(int) * bulbsSize);

    // turn[x] 为 1 表示第 x 个灯泡最终打开。
    int turn[101] = {0};
    *returnSize = 0;

    for (int i = 0; i < bulbsSize; i++)
    {
        // 每次出现都把该编号的状态翻转。
        if (turn[bulbs[i]] == 0)
        {
            turn[bulbs[i]] = 1;
        }
        else
        {
            turn[bulbs[i]] = 0;
        }
    }

    // 按编号从小到大收集最终打开的灯泡。
    for (int i = 1; i <= 100; i++)
    {
        if (turn[i] == 1)
        {
            result[*returnSize] = i;
            (*returnSize)++;
        }
    }

    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n + 100)`，其中 `n` 是 `bulbs` 的长度。
- 空间复杂度：`O(1)`。状态数组长度固定为 101；除返回数组外不随输入增长。

---

### 中等

12. [12. 力扣 15：三数之和](#leetcode-15)
13. [13. 力扣 18：四数之和](#leetcode-18)
14. [14. 力扣 16：最接近的三数之和](#leetcode-16)
15. [15. 力扣 11：盛最多水的容器](#leetcode-11)
16. [16. 力扣 5：最长回文子串](#leetcode-5)
17. [17. 力扣 19：删除链表的倒数第 N 个结点](#leetcode-19)
18. [18. 力扣 1992：找到所有的农场组](#leetcode-1992)
19. [19. 力扣 3738：替换至多一个元素后最长非递减子数组](#leetcode-3738)
20. [20. 力扣 3872：替换最多一个元素后的最长等差子数组](#leetcode-3872)
21. [21. 力扣 2104：子数组范围和](#leetcode-2104)
22. [22. 力扣 2：两数相加](#leetcode-2)
23. [23. 力扣 61：旋转链表](#leetcode-61)
24. [24. 力扣 142：环形链表 II](#leetcode-142)
25. [25. 力扣 319：灯泡开关](#leetcode-319)
26. [26. 力扣 672：灯泡开关 II](#leetcode-672)
27. [27. 力扣 1669：合并两个链表](#leetcode-1669)

#### <span id="leetcode-15"></span>12. 力扣 15：三数之和

**题号：** 15<br>
**题目：** 三数之和<br>
**难度：** 中等

##### 题目要求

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

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(n²)`。排序需要 `O(n log n)`，外层固定第一个数，内层双指针整体扫描一遍剩余区间，总计为 `O(n²)`。
- 空间复杂度：除返回结果外，双指针搜索只使用 `O(1)` 个额外变量；本实现额外预分配了 `O(n²)` 个结果指针和列宽数据。

#### <span id="leetcode-18"></span>13. 力扣 18：四数之和

**题号：** 18<br>
**题目：** 四数之和<br>
**难度：** 中等

##### 题目要求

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

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(n³)`。排序需要 `O(n log n)`，固定前两个数后使用双指针扫描剩余区间，三重循环总计为 `O(n³)`。
- 空间复杂度：双指针搜索只使用 `O(1)` 个额外变量；返回结果最坏为 `O(n³)`，本实现也按该规模进行了预分配。

#### <span id="leetcode-16"></span>14. 力扣 16：最接近的三数之和

**题号：** 16<br>
**题目：** 最接近的三数之和<br>
**难度：** 中等

##### 题目要求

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

##### 思路

先对数组排序，再固定第一个数 `nums[i]`，用 `left` 和 `right` 在右侧区间寻找另外两个数。每次用当前三数之和与 `target` 的差值绝对值更新答案；若当前和小于目标值就右移 `left`，否则左移 `right`。外层跳过重复的第一个数，避免重复检查相同组合。

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(n²)`。排序需要 `O(n log n)`，外层固定一个数，内层双指针最多扫描一遍剩余区间。
- 空间复杂度：`O(1)`。除排序内部可能使用的栈空间外，只使用常数个额外变量。

#### <span id="leetcode-11"></span>15. 力扣 11：盛最多水的容器

**题号：** 11<br>
**题目：** 盛最多水的容器<br>
**难度：** 中等

##### 题目要求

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

##### 思路

容器容量由左右两条线之间的距离和较短高度共同决定。初始时选择最左、最右两条线，此时宽度最大；之后每次只移动较短的一条线。因为保留短边并缩小宽度不可能得到更大的容量，而移动短边才有机会遇到更高的线。

##### 我的作答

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

##### 复杂度分析

- 时间复杂度：`O(n)`。左右指针合计最多移动 `n - 1` 次。
- 空间复杂度：`O(1)`。只保存当前容量、两个指针和临时计算结果。

#### <span id="leetcode-5"></span>16. 力扣 5：最长回文子串

**题号：** 5<br>
**题目：** 最长回文子串<br>
**难度：** 中等

##### 题目要求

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

##### 思路

回文串一定有一个中心，并且中心可能是单个字符，也可能是两个相同字符之间的位置。依次把每个字符作为奇数长度回文的中心，把每对相邻字符作为偶数长度回文的中心，向两边扩展，更新最长回文的起点和长度。最后按照记录的范围申请空间并复制结果。

##### 我的作答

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
    char* result = (char*)malloc(sizeof(char) * (length + 1));

    // 复制记录区间中的字符，并手动补上字符串结束符。
    strncpy(result, s + start, length);
    result[length] = '\0';

    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n²)`。共有 `2n - 1` 个中心，每次扩展最坏扫描 `O(n)` 个字符。
- 空间复杂度：`O(1)`。除长度为 `O(n)` 的返回字符串外，只使用常数个额外变量。

---

#### <span id="leetcode-19"></span>17. 力扣 19：删除链表的倒数第 N 个结点

**题号：** 19<br>
**题目：** 删除链表的倒数第 N 个结点<br>
**难度：** 中等

##### 题目要求

<p>给你一个链表，删除链表的倒数第&nbsp;<code>n</code><em>&nbsp;</em>个结点，并且返回链表的头结点。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="删除倒数第 2 个结点前后：链表 1 → 2 → 3 → 4 → 5 变为 1 → 2 → 3 → 5" src="/assets/img/posts/remove-nth-from-end.jpg"></p>

<pre>
<strong>输入：</strong>head = [1,2,3,4,5], n = 2
<strong>输出：</strong>[1,2,3,5]
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>head = [1], n = 1
<strong>输出：</strong>[]
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>head = [1,2], n = 1
<strong>输出：</strong>[1]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li>链表中结点的数目为 <code>sz</code></li>
	<li><code>1 &lt;= sz &lt;= 30</code></li>
	<li><code>0 &lt;= Node.val &lt;= 100</code></li>
	<li><code>1 &lt;= n &lt;= sz</code></li>
</ul>

<p><strong>进阶：</strong>你能尝试使用一趟扫描实现吗？</p>

##### 思路

在链表头前增加一个 `dummy` 结点，可以统一处理“要删除的是头结点”的情况。先让 `fast` 从 `dummy` 前进 `n + 1` 步，再让 `fast` 和 `slow` 同步前进；当 `fast` 到达空指针时，`slow` 恰好位于待删除结点的前一个结点。最后修改 `slow->next` 跳过目标结点即可。

##### 我的作答

```c
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* removeNthFromEnd(struct ListNode* head, int n) {
    // dummy 指向原链表头，使删除头结点时也能统一处理。
    struct ListNode *dummy = (struct ListNode *)malloc(sizeof(struct ListNode));
    dummy->val = 0;
    dummy->next = head;

    struct ListNode *fast = dummy;
    struct ListNode *slow = dummy;

    // 快指针先多走 n + 1 步。
    for (int i = 0; i < n + 1; i++)
    {
        fast = fast->next;
    }

    // 快慢指针同时前进，fast 到空时 slow 位于待删除结点的前驱。
    while (fast)
    {
        fast = fast->next;
        slow = slow->next;
    }

    // 跳过倒数第 n 个结点。
    slow->next = slow->next->next;

    // dummy 可能被删除，真正的链表头需要从 dummy->next 读取。
    struct ListNode *result = dummy->next;
    free(dummy);
    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(sz)`。快慢指针合计只遍历一轮链表。
- 空间复杂度：`O(1)`。只增加一个哑结点和两个指针。

---

#### <span id="leetcode-1992"></span>18. 力扣 1992：找到所有的农场组

**题号：** 1992<br>
**题目：** 找到所有的农场组<br>
**难度：** 中等

##### 题目要求

<p>给你一个下标从 <strong>0</strong> 开始、大小为 <code>m x n</code> 的二进制矩阵 <code>land</code> ，其中 <code>0</code> 表示一单位的森林土地，<code>1</code> 表示一单位的农场土地。</p>

<p>为了让农场保持有序，农场土地之间以矩形的 <strong>农场组</strong> 的形式存在。每一个农场组都 <strong>仅</strong> 包含农场土地。且题目保证不会有两个农场组相邻，也就是说一个农场组中的任何一块土地都 <strong>不会</strong> 与另一个农场组的任何一块土地在四个方向上相邻。</p>

<p><code>land</code> 可以用坐标系统表示，其中 <code>land</code> 左上角坐标为 <code>(0, 0)</code>，右下角坐标为 <code>(m - 1, n - 1)</code>。请你找出所有 <strong>农场组</strong> 最左上角和最右下角的坐标。一个左上角坐标为 <code>(r1, c1)</code> 且右下角坐标为 <code>(r2, c2)</code> 的 <strong>农场组</strong> 用长度为 4 的数组 <code>[r1, c1, r2, c2]</code> 表示。</p>

<p>请你返回一个二维数组，它包含若干个长度为 4 的子数组，每个子数组表示 <code>land</code> 中的一个 <strong>农场组</strong>。如果没有任何农场组，请你返回一个空数组。可以以 <strong>任意顺序</strong> 返回所有农场组。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img class="farmland-example-image" alt="农场矩阵 1、0、0；0、1、1；0、1、1，黄色格子组成两个农场组" src="/assets/img/posts/find-farmland-example-1.png" loading="lazy"></p>

<pre>
<strong>输入：</strong>land = [[1,0,0],[0,1,1],[0,1,1]]
<strong>输出：</strong>[[0,0,0,0],[1,1,2,2]]
<strong>解释：</strong>
第一个农场组的左上角为 land[0][0]，右下角为 land[0][0]。
第二个农场组的左上角为 land[1][1]，右下角为 land[2][2]。
</pre>

<p><strong class="example">示例 2：</strong></p>

<p><img class="farmland-example-image" alt="由四个 1 组成的 2 乘 2 农场矩阵" src="/assets/img/posts/find-farmland-example-2.png" loading="lazy"></p>

<pre>
<strong>输入：</strong>land = [[1,1],[1,1]]
<strong>输出：</strong>[[0,0,1,1]]
<strong>解释：</strong>
第一个农场组左上角为 land[0][0]，右下角为 land[1][1]。
</pre>

<p><strong class="example">示例 3：</strong></p>

<p><img class="farmland-example-image" alt="只包含一个 0 的 1 乘 1 矩阵" src="/assets/img/posts/find-farmland-example-3.png" loading="lazy"></p>

<pre>
<strong>输入：</strong>land = [[0]]
<strong>输出：</strong>[]
<strong>解释：</strong>
没有任何农场组。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>m == land.length</code></li>
	<li><code>n == land[i].length</code></li>
	<li><code>1 &lt;= m, n &lt;= 300</code></li>
	<li><code>land</code> 只包含 <code>0</code> 和 <code>1</code>。</li>
	<li>农场组都是 <strong>矩形</strong> 的形状。</li>
</ul>

##### 思路

每个矩形农场组只有最左上角的格子同时满足：自身为 `1`、左边不是 `1`、上边不是 `1`。找到这个起点后，分别向下、向右延伸，就能得到矩形的最后一行和最后一列。由于农场组互不相邻且都是矩形，从左上角扫描时可以保证每个农场组只被记录一次。

##### 我的作答

```c
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** findFarmland(int** land, int landSize, int* landColSize, int* returnSize, int** returnColumnSizes) {
    int m = landSize;
    int n = landColSize[0];

    // 互不相邻的农场组最多有 (m * n + 1) / 2 个。
    int **result = (int **)malloc(sizeof(int *) * (m * n + 1) / 2);
    *returnColumnSizes = (int *)malloc(sizeof(int) * (m * n + 1) / 2);
    *returnSize = 0;

    int column, row;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            // 只有农场组的左上角才需要开始统计：
            // 当前格为 1，且左边、上边都不是农场土地。
            if (land[i][j] != 1 || (j != 0 && land[i][j - 1] == 1) || (i != 0 && land[i - 1][j]))
            {
                continue;
            }

            int row = i;
            int column = j;

            // 从左上角向下，找到农场组的最后一行。
            while (row + 1 < m && land[row + 1][j] == 1)
            {
                row++;
            }

            // 从左上角向右，找到农场组的最后一列。
            while (column + 1 < n && land[i][column + 1] == 1)
            {
                column++;
            }

            result[*returnSize] = (int *)malloc(sizeof(int) * 4);
            result[*returnSize][0] = i;
            result[*returnSize][1] = j;
            result[*returnSize][2] = row;
            result[*returnSize][3] = column;
            (*returnColumnSizes)[*returnSize] = 4;
            (*returnSize)++;
        }
    }

    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(mn)`。每个格子最多被扫描常数次。
- 空间复杂度：除返回结果外为 `O(1)`；最坏情况下返回结果需要保存 `O(mn)` 个农场组坐标。

---

#### <span id="leetcode-3738"></span>19. 力扣 3738：替换至多一个元素后最长非递减子数组

**题号：** 3738<br>
**题目：** 替换至多一个元素后最长非递减子数组<br>
**难度：** 中等

##### 题目要求

<p>给你一个整数数组 <code>nums</code>。</p>

<p>你被允许 <strong>最多</strong> 将数组中的一个元素替换为任何其他整数值。</p>

<p>返回在执行至多一次替换后，可以获得的 <strong>最长非递减子数组</strong> 的长度。</p>

<p><strong>子数组</strong> 是数组中一段连续的元素序列。</p>

<p>如果数组中的每个元素都大于或等于其前一个元素（如果存在），则称该数组为 <strong>非递减</strong> 的。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [1,2,3,1,2]
<strong>输出：</strong>4
<strong>解释：</strong>
将 nums[3] = 1 替换为 3 得到数组 [1,2,3,3,2]。
最长非递减子数组是 [1,2,3,3]，其长度为 4。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [2,2,2,2,2]
<strong>输出：</strong>5
<strong>解释：</strong>
nums 中的所有元素都相等，因此它本身已是非递减的，整个 nums 构成一个长度为 5 的子数组。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 10<sup>5</sup></code></li>
	<li><code>-10<sup>9</sup> &lt;= nums[i] &lt;= 10<sup>9</sup></code></li>
</ul>

##### 思路

先分别预处理：

- `left[i]`：以 `i` 结尾的最长非递减子数组长度；
- `right[i]`：以 `i` 开头的最长非递减子数组长度。

接着枚举被替换的位置 `i`。如果只接上左段或右段，长度是较长一侧再加 `1`；如果同时接上左右两段，还必须满足 `nums[i - 1] <= nums[i + 1]`，此时可以把 `nums[i]` 替换成位于两者之间的值，得到 `left[i - 1] + right[i + 1] + 1`。

##### 解法一：逐分支判断

```c
int longestSubarray(int* nums, int numsSize) {
    int *left = (int *)malloc(numsSize * sizeof(int));
    int *right = (int *)malloc(numsSize * sizeof(int));
    int result = 0;

    if (numsSize == 1)
    {
        result = 1;
        free(left);
        free(right);
        return result;
    }

    // left[i] 记录以 i 结尾的最长非递减子数组长度。
    left[0] = 1;
    for (int i = 1; i < numsSize; i++)
    {
        if (nums[i] >= nums[i - 1])
        {
            left[i] = left[i - 1] + 1;
        }
        else
        {
            left[i] = 1;
        }
    }

    // right[i] 记录以 i 开头的最长非递减子数组长度。
    right[numsSize - 1] = 1;
    for (int i = numsSize - 2; i >= 0; i--)
    {
        if (nums[i] <= nums[i + 1])
        {
            right[i] = right[i + 1] + 1;
        }
        else
        {
            right[i] = 1;
        }
    }

    int curMax = 0;
    for (int i = 0; i < numsSize; i++)
    {
        // 当左侧长度更长时，把 nums[i] 接到左侧序列末尾。
        if (i != 0 && i != numsSize - 1 && left[i - 1] > right[i + 1])
        {
            if (curMax < left[i - 1] + 1)
            {
                curMax = left[i - 1] + 1;
            }
        }

        // 当右侧长度更长时，把 nums[i] 放到右侧序列开头。
        if (i != 0 && i != numsSize - 1 && left[i - 1] < right[i + 1])
        {
            if (curMax < right[i + 1] + 1)
            {
                curMax = right[i + 1] + 1;
            }
        }

        // 首元素被替换时，只能向右衔接。
        if (i == 0 && curMax < right[i + 1] + 1)
            curMax = right[i + 1] + 1;

        // 尾元素被替换时，只能向左衔接。
        if (i == numsSize - 1 && curMax < left[i - 1] + 1)
            curMax = left[i - 1] + 1;

        // 中间位置同时衔接左右两段时，还需保证两端可以直接过渡。
        if (i != 0 && i != numsSize - 1 && nums[i - 1] <= nums[i + 1])
        {
            if (curMax < left[i - 1] + right[i + 1] + 1)
            {
                curMax = left[i - 1] + right[i + 1] + 1;
            }
        }
    }

    result = curMax;
    free(left);
    free(right);
    return result;
}
```

这版把左右边界、左右长度不等和两侧同时衔接分别写成独立分支。需要注意的是，它只更新严格更长的一侧；当左右长度相等且不能双向衔接时，会漏掉长度为 `left[i - 1] + 1` 的候选，因此以解法二作为最终版本。

<div class="solution-divider" role="separator" aria-label="解法一与解法二分隔"></div>

##### 解法二：统一边界写法

```c
int longestSubarray(int* nums, int numsSize) {
    int result = 0;
    if (numsSize == 1)
    {
        result = 1;
        return result;
    }

    int *left = (int *)malloc(numsSize * sizeof(int));
    int *right = (int *)malloc(numsSize * sizeof(int));

    // left[i] 记录以 i 结尾的最长非递减子数组长度。
    left[0] = 1;
    for (int i = 1; i < numsSize; i++)
    {
        if (nums[i] >= nums[i - 1])
        {
            left[i] = left[i - 1] + 1;
        }
        else
        {
            left[i] = 1;
        }
    }

    // right[i] 记录以 i 开头的最长非递减子数组长度。
    right[numsSize - 1] = 1;
    for (int i = numsSize - 2; i >= 0; i--)
    {
        if (nums[i] <= nums[i + 1])
        {
            right[i] = right[i + 1] + 1;
        }
        else
        {
            right[i] = 1;
        }
    }

    int curMax = 0;
    for (int i = 0; i < numsSize; i++)
    {
        // 边界位置没有某一侧，缺失的一侧长度记为 0。
        int leftlen = (i > 0) ? left[i - 1] : 0;
        int rightlen = (i < numsSize - 1) ? right[i + 1] : 0;

        // 替换 nums[i] 后，至少可以连接左侧或右侧中较长的一段。
        int oneSide = (leftlen > rightlen) ? leftlen + 1 : rightlen + 1;
        if (oneSide > curMax)
        {
            curMax = oneSide;
        }

        // 两侧可以同时连接时，替换 nums[i] 后可得到完整跨度。
        if (leftlen > 0 && rightlen > 0 && nums[i - 1] <= nums[i + 1])
        {
            if (curMax < leftlen + rightlen + 1)
            {
                curMax = leftlen + rightlen + 1;
            }
        }
    }

    result = curMax;
    free(left);
    free(right);
    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。正反扫描和枚举替换位置各执行一次线性遍历。
- 空间复杂度：`O(n)`。使用两个长度为 `n` 的辅助数组。

---

#### <span id="leetcode-3872"></span>20. 力扣 3872：替换最多一个元素后的最长等差子数组

**题号：** 3872<br>
**题目：** 替换最多一个元素后的最长等差子数组<br>
**难度：** 中等

##### 题目要求

<p>给你一个整数数组 <code>nums</code>。</p>

<p>如果子数组中相邻元素的差值是一个常数，那么这个子数组被称为 <strong>等差子数组</strong>。</p>

<p>你可以将 <code>nums</code> 中的 <strong>最多</strong> 一个元素替换为任意一个<strong>整数</strong>。然后，从 <code>nums</code> 中选择一个等差子数组。</p>

<p>返回一个整数，该整数表示你可以选择的 <strong>最长</strong> 等差子数组的长度。</p>

<p><strong>子数组</strong> 是数组中一段连续的元素序列。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [9,7,5,10,1]
<strong>输出：</strong>5
<strong>解释：</strong>
将 nums[3] = 10 替换为 3，数组变为 [9,7,5,3,1]。
选择子数组 [9,7,5,3,1]，它是等差子数组，相邻元素的公差为 -2。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [1,2,6,7]
<strong>输出：</strong>3
<strong>解释：</strong>
将 nums[0] = 1 替换为 -2，数组变为 [-2,2,6,7]。
选择子数组 [-2,2,6]，它是等差子数组，相邻元素的公差为 4。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>4 &lt;= nums.length &lt;= 10<sup>5</sup></code></li>
	<li><code>1 &lt;= nums[i] &lt;= 10<sup>5</sup></code></li>
</ul>

##### 思路

与上一题类似，先分别计算以每个位置结尾、开头的等差子数组长度 `left[i]` 和 `right[i]`，初始两项都可以构成长度为 `2` 的等差子数组。

枚举被替换的位置 `i` 时，除了可以连接较长的一侧并在末尾补上 `nums[i]`，还要判断能否只借用一个相邻元素来衔接右侧或左侧的等差序列，以及能否同时衔接左右两段。衔接左右两侧时，`nums[i]` 应等于两端中点，因此两段公差的绝对值相等且方向相同，同时满足 `nums[i + 1] - nums[i - 1]` 等于两倍公差。

##### 解法一：逐项判断衔接条件

```c
int longestArithmetic(int* nums, int numsSize) {
    int result = 0;
    if (numsSize <= 3)
    {
        return numsSize;
    }

    int *left = (int *)malloc(sizeof(int) * numsSize);
    int *right = (int *)malloc(sizeof(int) * numsSize);

    // left[i] 记录以 i 结尾的最长等差子数组长度。
    left[0] = 1;
    left[1] = 2;
    for (int i = 2; i < numsSize; i++)
    {
        if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
        {
            left[i] = left[i - 1] + 1;
        }
        else
        {
            left[i] = 2;
        }
    }

    // right[i] 记录以 i 开头的最长等差子数组长度。
    right[numsSize - 1] = 1;
    right[numsSize - 2] = 2;
    for (int i = numsSize - 3; i >= 0; i--)
    {
        if (nums[i] - nums[i + 1] == nums[i + 1] - nums[i + 2])
        {
            right[i] = right[i + 1] + 1;
        }
        else
        {
            right[i] = 2;
        }
    }

    int curMax = 0;
    for (int i = 0; i < numsSize; i++)
    {
        int leftlen = (i > 0) ? left[i - 1] : 0;
        int rightlen = (i < numsSize - 1) ? right[i + 1] : 0;

        // 只接上较长的一侧。
        int oneSide = (leftlen > rightlen) ? leftlen + 1 : rightlen + 1;
        if (oneSide > curMax)
            curMax = oneSide;

        if (rightlen > 0 && leftlen > 0)
        {
            // 借用左侧一个元素，衔接右侧的等差序列。
            if (rightlen >= 2 &&
                (nums[i + 2] - nums[i + 1]) * 2 == nums[i + 1] - nums[i - 1] &&
                curMax < rightlen + 2)
            {
                curMax = rightlen + 2;
            }

            // 借用右侧一个元素，衔接左侧的等差序列。
            if (leftlen >= 2 &&
                (nums[i - 2] - nums[i - 1]) * 2 == nums[i - 1] - nums[i + 1] &&
                curMax < leftlen + 2)
            {
                curMax = leftlen + 2;
            }

            // 左右两段公差一致，并且中间位置正好补齐二倍公差。
            if (leftlen >= 2 && rightlen >= 2 &&
                nums[i + 2] - nums[i + 1] == nums[i - 1] - nums[i - 2] &&
                (nums[i + 2] - nums[i + 1]) * 2 == nums[i + 1] - nums[i - 1] &&
                curMax < leftlen + rightlen + 1)
            {
                curMax = leftlen + rightlen + 1;
            }
        }
    }

    result = curMax;
    free(left);
    free(right);
    return result;
}
```

这版直接展开左右边界和各类衔接条件，便于逐步核对每一种组合。

<div class="solution-divider" role="separator" aria-label="解法一与解法二分隔"></div>

##### 解法二：拆分公差变量

```c
int longestArithmetic(int* nums, int numsSize) {
    int result = 0;
    if (numsSize <= 3)
    {
        return numsSize;
    }

    int *left = (int *)malloc(sizeof(int) * numsSize);
    int *right = (int *)malloc(sizeof(int) * numsSize);

    // left[i] 记录以 i 结尾的最长等差子数组长度。
    left[0] = 1;
    left[1] = 2;
    for (int i = 2; i < numsSize; i++)
    {
        if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2])
        {
            left[i] = left[i - 1] + 1;
        }
        else
        {
            left[i] = 2;
        }
    }

    // right[i] 记录以 i 开头的最长等差子数组长度。
    right[numsSize - 1] = 1;
    right[numsSize - 2] = 2;
    for (int i = numsSize - 3; i >= 0; i--)
    {
        if (nums[i] - nums[i + 1] == nums[i + 1] - nums[i + 2])
        {
            right[i] = right[i + 1] + 1;
        }
        else
        {
            right[i] = 2;
        }
    }

    int curMax = 0;
    for (int i = 0; i < numsSize; i++)
    {
        // 边界位置缺失的一侧长度记为 0。
        int leftlen = (i > 0) ? left[i - 1] : 0;
        int rightlen = (i < numsSize - 1) ? right[i + 1] : 0;

        // 只接上较长的一侧，并把当前元素放在序列末尾。
        int oneSide = (leftlen > rightlen) ? leftlen + 1 : rightlen + 1;
        if (oneSide > curMax)
            curMax = oneSide;

        if (rightlen > 0 && leftlen > 0)
        {
            // nums[i + 1] - nums[i - 1] 是跨过 nums[i] 时两份公差的差。
            int gap = nums[i + 1] - nums[i - 1];

            // 只借用左侧一个元素衔接右侧等差序列。
            if (rightlen >= 2)
            {
                int dright = nums[i + 2] - nums[i + 1];
                if (dright * 2 == gap && curMax < rightlen + 2)
                    curMax = rightlen + 2;
            }

            // 只借用右侧一个元素衔接左侧等差序列。
            if (leftlen >= 2)
            {
                int dleft = nums[i - 1] - nums[i - 2];
                if (dleft * 2 == gap && curMax < leftlen + 2)
                    curMax = leftlen + 2;
            }

            // 同时衔接左右两段完整等差序列。
            if (leftlen >= 2 && rightlen >= 2)
            {
                int dleft = nums[i - 1] - nums[i - 2];
                int dright = nums[i + 2] - nums[i + 1];
                if (dleft == dright && dleft * 2 == gap && curMax < leftlen + rightlen + 1)
                    curMax = leftlen + rightlen + 1;
            }
        }
    }

    result = curMax;
    free(left);
    free(right);
    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。动态规划预处理和枚举替换位置都只进行线性次操作。
- 空间复杂度：`O(n)`。使用两个长度为 `n` 的辅助数组。

---

#### <span id="leetcode-2104"></span>21. 力扣 2104：子数组范围和

**题号：** 2104<br>
**题目：** 子数组范围和<br>
**难度：** 中等

##### 题目要求

<p>给你一个整数数组 <code>nums</code> 。<code>nums</code> 中，子数组的 <strong>范围</strong> 是子数组中最大元素和最小元素的差值。</p>

<p>返回 <code>nums</code> 中 <strong>所有</strong> 子数组范围的 <strong>和</strong> 。</p>

<p>子数组是数组中一个连续 <strong>非空</strong> 的元素序列。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [1,2,3]
<strong>输出：</strong>4
<strong>解释：</strong>nums 的 6 个子数组如下所示：
[1]，范围 = 最大 - 最小 = 1 - 1 = 0
[2]，范围 = 2 - 2 = 0
[3]，范围 = 3 - 3 = 0
[1,2]，范围 = 2 - 1 = 1
[2,3]，范围 = 3 - 2 = 1
[1,2,3]，范围 = 3 - 1 = 2
所有范围的和是 0 + 0 + 0 + 1 + 1 + 2 = 4
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [1,3,3]
<strong>输出：</strong>4
<strong>解释：</strong>nums 的 6 个子数组如下所示：
[1]，范围 = 最大 - 最小 = 1 - 1 = 0
[3]，范围 = 3 - 3 = 0
[3]，范围 = 3 - 3 = 0
[1,3]，范围 = 3 - 1 = 2
[3,3]，范围 = 3 - 3 = 0
[1,3,3]，范围 = 3 - 1 = 2
所有范围的和是 0 + 0 + 0 + 2 + 0 + 2 = 4
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>nums = [4,-2,-3,4,1]
<strong>输出：</strong>59
<strong>解释：</strong>nums 中所有子数组范围的和是 59
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 1000</code></li>
	<li><code>-10<sup>9</sup> &lt;= nums[i] &lt;= 10<sup>9</sup></code></li>
</ul>

<p><strong>进阶：</strong>你可以设计一种时间复杂度为 <code>O(n)</code> 的解决方案吗？</p>

##### 思路

枚举子数组的左端点 `i`，再向右扩展右端点 `j`，同时维护当前区间的最小值和最大值。每加入一个元素，就把当前区间的 `max - min` 累加到答案中。

##### 我的作答

```c
int Max(int a, int b)
{
    int m = (a > b) ? a : b;
    return m;
}

int Min(int a, int b)
{
    int m = (a < b) ? a : b;
    return m;
}

long long subArrayRanges(int* nums, int numsSize) {
    long long result = 0;

    // 固定左端点 i，再枚举所有右端点 j。
    for (int i = 0; i < numsSize; i++)
    {
        int min = INT_MAX;
        int max = INT_MIN;

        for (int j = i; j < numsSize; j++)
        {
            min = Min(min, nums[j]);
            max = Max(max, nums[j]);
            result += max - min;
        }
    }

    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n²)`。需要枚举所有子数组。
- 空间复杂度：`O(1)`。只维护当前区间的最小值和最大值。

---

#### <span id="leetcode-2"></span>22. 力扣 2：两数相加

**题号：** 2<br>
**题目：** 两数相加<br>
**难度：** 中等

##### 题目要求

<p>给你两个 <strong>非空</strong> 的链表，表示两个非负的整数。它们每位数字都是按照 <strong>逆序</strong> 的方式存储的，并且每个节点只能存储 <strong>一位</strong> 数字。</p>

<p>请你将两个数相加，并以相同形式返回一个表示和的链表。</p>

<p>你可以假设除了数字 0 之外，这两个数都不会以 0 开头。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="链表 2、4、3 与 5、6、4 相加得到 7、0、8" src="/assets/img/posts/add-two-numbers.jpg"></p>

<pre>
<strong>输入：</strong>l1 = [2,4,3], l2 = [5,6,4]
<strong>输出：</strong>[7,0,8]
<strong>解释：</strong>342 + 465 = 807。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>l1 = [0], l2 = [0]
<strong>输出：</strong>[0]
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
<strong>输出：</strong>[8,9,9,9,0,0,0,1]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li>每个链表中的节点数在范围 <code>[1, 100]</code> 内</li>
	<li><code>0 &lt;= Node.val &lt;= 9</code></li>
	<li>题目数据保证列表表示的数字不含前导零</li>
</ul>

##### 思路

两个链表都从最低位开始存储，因此可以从头同步遍历。每一轮取两个结点当前位与进位相加，新结点保存 `sum % 10`，并把 `sum / 10` 留给下一位；任一链表结束后按 0 处理，最后还要处理可能剩余的进位。

##### 我的作答

```c
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* createnode(int val)
{
    struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode));
    node->val = val;
    node->next = NULL;
    return node;
}

struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    int carrier = 0;
    struct ListNode *dummy = createnode(0);
    struct ListNode *node = dummy;

    while (l1 != NULL || l2 != NULL || carrier != 0)
    {
        int sum = (l1 != NULL ? l1->val : 0) + (l2 != NULL ? l2->val : 0) + carrier;

        // 当前位只保留个位，十位作为下一次的进位。
        node->next = createnode(sum % 10);
        node = node->next;
        carrier = sum / 10;

        if (l1 != NULL)
            l1 = l1->next;
        if (l2 != NULL)
            l2 = l2->next;
    }

    struct ListNode* result = dummy->next;
    free(dummy);
    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(max(m, n))`。两个链表各遍历一次。
- 空间复杂度：除保存结果的链表外为 `O(1)`。

---

#### <span id="leetcode-61"></span>23. 力扣 61：旋转链表

**题号：** 61<br>
**题目：** 旋转链表<br>
**难度：** 中等

##### 题目要求

<p>给你一个链表的头节点 <code>head</code>，旋转链表，将链表每个节点向右移动 <code>k</code> 个位置。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="链表 1、2、3、4、5 依次右移一位和两位的示意图" src="/assets/img/posts/rotate-right-1.jpg"></p>

<pre>
<strong>输入：</strong>head = [1,2,3,4,5], k = 2
<strong>输出：</strong>[4,5,1,2,3]
</pre>

<p><strong class="example">示例 2：</strong></p>

<p><img alt="链表 0、1、2 连续右移一至四位的循环变化示意图" src="/assets/img/posts/rotate-right-2.jpg"></p>

<pre>
<strong>输入：</strong>head = [0,1,2], k = 4
<strong>输出：</strong>[2,0,1]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li>链表中节点的数目在范围 <code>[0, 500]</code> 内</li>
	<li><code>-100 &lt;= Node.val &lt;= 100</code></li>
	<li><code>0 &lt;= k &lt;= 2 * 10<sup>9</sup></code></li>
</ul>

##### 思路

先遍历链表得到结点总数，并把 `k` 对结点数取模。再让 `p` 从头节点前进 `k` 步，随后 `p`、`q` 同步前进；当 `p` 到达尾结点时，`q` 正好位于新链表的尾结点。把原尾结点接回头部，再断开 `q` 的后继即可完成旋转。

##### 我的作答

```c
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* rotateRight(struct ListNode* head, int k) {
    if (head == NULL)
    {
        return NULL;
    }

    struct ListNode* p = head;
    struct ListNode* q = head;
    int count = 1;

    // 先走完整条链表，得到结点总数并让 p 停在尾结点。
    while (p->next != NULL)
    {
        p = p->next;
        count++;
    }
    p = head;

    // 旋转 count 次会回到原链表，因此先对 count 取模。
    k = k % count;

    // p 先前进 k 步，使 p、q 保持 k 个结点的距离。
    for (int i = 0; i < k; i++)
    {
        p = p->next;
    }

    // p 到达尾结点时，q 指向新链表的尾结点。
    while (p->next != NULL)
    {
        p = p->next;
        q = q->next;
    }

    // 原尾结点接回头部，再从 q 后断开。
    p->next = head;
    head = q->next;
    q->next = NULL;
    return head;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。求长度和寻找断开位置各遍历一次链表。
- 空间复杂度：`O(1)`。只使用常数个指针和计数变量。

---

#### <span id="leetcode-142"></span>24. 力扣 142：环形链表 II

**题号：** 142<br>
**题目：** 环形链表 II<br>
**难度：** 中等

##### 题目要求

<p>给定一个链表的头节点 <code>head</code>，返回链表开始入环的第一个节点。如果链表无环，则返回 <code>null</code>。</p>

<p>如果链表中有某个节点，可以通过连续跟踪 <code>next</code> 指针再次到达，则链表中存在环。为了表示给定链表中的环，评测系统内部使用整数 <code>pos</code> 来表示链表尾连接到链表中的位置（索引从 0 开始）。如果 <code>pos</code> 是 <code>-1</code>，则在该链表中没有环。<strong>注意：<code>pos</code> 不作为参数进行传递，仅仅是为了标识链表的实际情况。</strong></p>

<p><strong>不允许修改</strong> 链表。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="环形链表示例：3 指向 2，2 指向 0，0 指向 -4，-4 再回到 2" src="/assets/img/posts/circular-linked-list.png"></p>

<pre>
<strong>输入：</strong>head = [3,2,0,-4], pos = 1
<strong>输出：</strong>返回索引为 1 的链表节点
<strong>解释：</strong>链表中有一个环，其尾部连接到第二个节点。
</pre>

<p><strong class="example">示例 2：</strong></p>

<p><img alt="环形链表示例：1 指向 2，2 再回到 1" src="/assets/img/posts/circular-linked-list-test2.png"></p>

<pre>
<strong>输入：</strong>head = [1,2], pos = 0
<strong>输出：</strong>返回索引为 0 的链表节点
<strong>解释：</strong>链表中有一个环，其尾部连接到第一个节点。
</pre>

<p><strong class="example">示例 3：</strong></p>

<p><img alt="非环形链表示例：只有一个节点 1" src="/assets/img/posts/circular-linked-list-test3.png"></p>

<pre>
<strong>输入：</strong>head = [1], pos = -1
<strong>输出：</strong>返回 null
<strong>解释：</strong>链表中没有环。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li>链表中节点的数目范围在范围 <code>[0, 10<sup>4</sup>]</code> 内</li>
	<li><code>-10<sup>5</sup> &lt;= Node.val &lt;= 10<sup>5</sup></code></li>
	<li><code>pos</code> 的值为 <code>-1</code> 或者链表中的一个有效索引</li>
</ul>

<p><strong>进阶：</strong>你是否可以使用 <code>O(1)</code> 空间解决此题？</p>

##### 思路

先用快慢指针判断是否有环并找到相遇点。若有环，再让一个指针从 `head` 出发、另一个从相遇点出发，每次都只走一步；它们再次相遇的位置就是入环的第一个结点。

##### 我的作答

```c
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode *detectCycle(struct ListNode *head) {
    if (head == NULL)
        return NULL;

    struct ListNode* fast = head;
    struct ListNode* slow = head;

    while (fast != NULL && fast->next != NULL)
    {
        fast = fast->next->next;
        slow = slow->next;

        // 快慢指针相遇，说明链表中存在环。
        if (fast == slow)
            break;
    }

    // 无环时 fast 已到末尾，或快慢指针未在环中相遇。
    if (fast != slow || fast->next == NULL || fast == NULL)
        return NULL;

    // 从 head 和相遇点同步前进，再次相遇即为入环点。
    struct ListNode* pos = head;
    while (pos != slow)
    {
        pos = pos->next;
        slow = slow->next;
    }

    return pos;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。快慢指针各遍历链表至多两轮。
- 空间复杂度：`O(1)`。只使用三个指针。

---

#### <span id="leetcode-319"></span>25. 力扣 319：灯泡开关

**题号：** 319<br>
**题目：** 灯泡开关<br>
**难度：** 中等

##### 题目要求

<p>初始时有 <code>n</code> 个灯泡处于关闭状态。第一轮，你将会打开所有灯泡。接下来的第二轮，你将会每两个灯泡关闭第二个。</p>

<p>第三轮，你每三个灯泡就切换第三个灯泡的开关（即，打开变关闭，关闭变打开）。第 <code>i</code> 轮，你每 <code>i</code> 个灯泡就切换第 <code>i</code> 个灯泡的开关。直到第 <code>n</code> 轮，你只需要切换最后一个灯泡的开关。</p>

<p>找出并返回 <code>n</code> 轮后有多少个亮着的灯泡。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="三个灯泡经过第一、二、三轮后只有第一个灯泡保持亮起" src="/assets/img/posts/bulb-switch.jpg"></p>

<pre>
<strong>输入：</strong>n = 3
<strong>输出：</strong>1
<strong>解释：</strong>
初始时，灯泡状态 [关闭, 关闭, 关闭]。
第一轮后，灯泡状态 [开启, 开启, 开启]。
第二轮后，灯泡状态 [开启, 关闭, 开启]。
第三轮后，灯泡状态 [开启, 关闭, 关闭]。
你应该返回 1，因为只有一个灯泡还亮着。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>n = 0
<strong>输出：</strong>0
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>n = 1
<strong>输出：</strong>1
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>0 &lt;= n &lt;= 10<sup>9</sup></code></li>
</ul>

##### 思路

对于第 `i` 个灯泡，如果 `d` 是 `i` 的因子，那么会在第 `d` 轮切换它。因此，`i` 的因子个数就是它被切换的次数。灯泡初始关闭，只有切换奇数次才会亮着。

整数 `i` 若有一个因子 `d`，通常还对应另一个因子 `i / d`，两者成对出现；只有 `i` 是完全平方数时，因子 `√i` 会与自身配对，使因子总数为奇数。于是问题等价于统计 `1` 到 `n` 中有多少个完全平方数。设完全平方数为 `k²`，由 `1 ≤ k² ≤ n` 得 `1 ≤ k ≤ ⌊√n⌋`，答案是 `⌊√n⌋`。

##### 我的作答

```c
int bulbSwitch(int n) {
    return sqrt(n);
}
```

##### 复杂度分析

- 时间复杂度：`O(1)`。直接计算 `sqrt(n)`。
- 空间复杂度：`O(1)`。不需要额外存储。

---

#### <span id="leetcode-672"></span>26. 力扣 672：灯泡开关 II

**题号：** 672<br>
**题目：** 灯泡开关 II<br>
**难度：** 中等

##### 题目要求

<p>房间中有 <code>n</code> 只已经打开的灯泡，编号从 <code>1</code> 到 <code>n</code>。墙上挂着 <strong>4 个开关</strong>。</p>

<p>这 4 个开关各自都具有不同的功能，其中：</p>

<ul>
	<li><strong>开关 1：</strong>反转当前所有灯的状态（即开变为关，关变为开）</li>
	<li><strong>开关 2：</strong>反转编号为偶数的灯的状态（即 2, 4, ...）</li>
	<li><strong>开关 3：</strong>反转编号为奇数的灯的状态（即 1, 3, ...）</li>
	<li><strong>开关 4：</strong>反转编号为 j = 3k + 1 的灯的状态，其中 k = 0, 1, 2, ...（即 1, 4, 7, 10, ...）</li>
</ul>

<p>你必须 <strong>恰好</strong> 按压开关 <code>presses</code> 次。每次按压，你都需要从 4 个开关中选出一个来执行按压操作。</p>

<p>给你两个整数 <code>n</code> 和 <code>presses</code>，执行完所有按压之后，返回 <strong>不同可能状态</strong> 的数量。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>n = 1, presses = 1
<strong>输出：</strong>2
<strong>解释：</strong>状态可以是：
- 按压开关 1，[关]
- 按压开关 2，[开]
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>n = 2, presses = 1
<strong>输出：</strong>3
<strong>解释：</strong>状态可以是：
- 按压开关 1，[关, 关]
- 按压开关 2，[开, 关]
- 按压开关 3，[关, 开]
</pre>

<p><strong class="example">示例 3：</strong></p>

<pre>
<strong>输入：</strong>n = 3, presses = 1
<strong>输出：</strong>4
<strong>解释：</strong>状态可以是：
- 按压开关 1，[关, 关, 关]
- 按压开关 2，[关, 开, 关]
- 按压开关 3，[开, 关, 开]
- 按压开关 4，[关, 开, 开]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= n &lt;= 1000</code></li>
	<li><code>0 &lt;= presses &lt;= 1000</code></li>
</ul>

##### 解题思路

如果不进行任何优化进行搜索，需要按 `presses` 次，每次有 4 种选择，那么一共有 `4^presses` 种按动选择，每种选择消耗 `O(n)` 时间计算状态，则最终的时间复杂度为 `O(n × 4^presses)`。经过思考，可以从以下角度降低搜索空间。

首先，不需要考虑按钮按动的顺序，而只需要考虑每个按钮被按了几次；在按钮按动次数一样的情况下，顺序不影响灯泡最后的状态。更进一步地，不需要考虑每个按钮具体被按了几次，而只需要考虑被按了奇数次还是偶数次即可，某个键每多按或少按 2 次及其倍数次，也不影响最后的状态。

其次，观察每个按钮的效果，可以发现所有按钮可以根据编号划分为以下 4 组，周期为 6，下列编号中 `k ≥ 0`：

- 编号为 `6k + 1`，受按钮 1、3、4 影响；
- 编号为 `6k + 2, 6k + 6`，受按钮 1、2 影响；
- 编号为 `6k + 3, 6k + 5`，受按钮 1、3 影响；
- 编号为 `6k + 4`，受按钮 1、2、4 影响。

因此，只需要考虑四个灯泡，即可知道所有灯泡最后的状态了。

编写代码时，可以用一个长度为 4 的数组 `pressArr` 表示 4 个按钮的按动情况。一个整数 `status` 表示四组灯泡亮灭的状态。最后计算遇到过几种不同的状态即可。

##### 我的作答

```c
int flipLights(int n, int presses) {
    // 一次也不能按，只有初始状态这一种结果。
    if (presses == 0)
        return 1;

    // 只有一个灯泡时，不同开关最多产生两种效果。
    if (n == 1)
        return 2;

    // 两个灯泡时，按一次有 3 种状态，按两次及以上有 4 种状态。
    else if (n == 2)
        return presses == 1 ? 3 : 4;

    // 至少三个灯泡时，结果只与按压次数的少量情况有关。
    else
        return presses == 1 ? 4 : presses == 2 ? 7 : 8;
}
```

##### 复杂度分析

- 时间复杂度：`O(1)`。只进行常数次条件判断。
- 空间复杂度：`O(1)`。不需要额外空间。

---

#### <span id="leetcode-1669"></span>27. 力扣 1669：合并两个链表

**题号：** 1669<br>
**题目：** 合并两个链表<br>
**难度：** 中等

##### 题目要求

<p>给你两个链表 <code>list1</code> 和 <code>list2</code>，它们包含的元素分别为 <code>n</code> 个和 <code>m</code> 个。</p>

<p>请你将 <code>list1</code> 中下标从 <code>a</code> 到 <code>b</code> 的全部节点都删除，并将 <code>list2</code> 接在被删除节点的位置。</p>

<p>下图中蓝色边和节点展示了操作后的结果：</p>

<p><img alt="从 list1 中删除下标 a 到 b 的节点并接入 list2 的结构示意" src="/assets/img/posts/merge-in-between-overview.png"></p>

<p>请你返回结果链表的头指针。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="合并两个链表示例一：删除 list1 中的 6 和 9，并接入 list2 的三个节点" src="/assets/img/posts/merge-in-between-example-1.png"></p>

<pre>
<strong>输入：</strong>list1 = [10,1,13,6,9,5], a = 3, b = 4, list2 = [1000000,1000001,1000002]
<strong>输出：</strong>[10,1,13,1000000,1000001,1000002,5]
<strong>解释：</strong>我们删除 list1 中下标为 3 和 4 的两个节点，并将 list2 接在该位置。上图中蓝色的边和节点为答案链表。
</pre>

<p><strong class="example">示例 2：</strong></p>

<p><img alt="合并两个链表示例二：删除 list1 中下标 2 到 5 的节点并接入 list2 的五个节点" src="/assets/img/posts/merge-in-between-example-2.png"></p>

<pre>
<strong>输入：</strong>list1 = [0,1,2,3,4,5,6], a = 2, b = 5, list2 = [1000000,1000001,1000002,1000003,1000004]
<strong>输出：</strong>[0,1,1000000,1000001,1000002,1000003,1000004,6]
<strong>解释：</strong>上图中蓝色的边和节点为答案链表。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>3 &lt;= list1.length &lt;= 10<sup>4</sup></code></li>
	<li><code>1 &lt;= a &lt;= b &lt; list1.length - 1</code></li>
	<li><code>1 &lt;= list2.length &lt;= 10<sup>4</sup></code></li>
</ul>

##### 思路

从头遍历 `list1`，在下标 `a - 1` 处记录删除区间的前驱 `p`，在下标 `b` 后再记录后继 `q`。找到 `list2` 的尾结点后，删除 `list1` 中下标 `a..b` 的结点，再把 `p` 接到 `list2`、`list2` 尾部接到 `q`。

##### 我的作答

```c
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* mergeInBetween(struct ListNode* list1, int a, int b, struct ListNode* list2) {
    struct ListNode* temp = list1;
    struct ListNode* p = list1;
    struct ListNode* q;

    // 找到被删除区间的前驱 p，并让 temp 停在下标 b 的结点。
    for (int i = 1; i <= b; i++)
    {
        if (i == a)
            p = temp;
        temp = temp->next;
    }
    q = temp->next;

    // 找到 list2 的尾结点，稍后用来接回 q。
    struct ListNode* tail = list2;
    while (tail->next != NULL)
    {
        tail = tail->next;
    }

    // 释放 list1 中下标 a 到 b 的结点。
    struct ListNode* del = p->next;
    for (int i = a; i <= b; i++)
    {
        struct ListNode* next = del->next;
        free(del);
        del = next;
    }

    p->next = list2;
    tail->next = q;

    return list1;
}
```

##### 复杂度分析

- 时间复杂度：`O(n + m)`。需要遍历 `list1` 找到删除区间，并遍历 `list2` 找到尾结点。
- 空间复杂度：`O(1)`。只使用常数个指针。

---

### 困难

28. [28. 力扣 42：接雨水](#leetcode-42)
29. [29. 力扣 3500：将数组分割为子数组的最小代价](#leetcode-3500)

#### <span id="leetcode-42"></span>28. 力扣 42：接雨水

**题号：** 42<br>
**题目：** 接雨水<br>
**难度：** 困难

##### 题目要求

<p>给定&nbsp;<code>n</code> 个非负整数表示每个宽度为 <code>1</code> 的柱子的高度图，计算按此排列的柱子，下雨之后能接多少雨水。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<p><img alt="接雨水示例：数组为 0、1、0、2、1、0、1、3、2、1、2、1，蓝色部分表示接到的 6 单位雨水" src="/assets/img/posts/rainwater-trap.png"></p>

<pre>
<strong>输入：</strong>height = [0,1,0,2,1,0,1,3,2,1,2,1]
<strong>输出：</strong>6
<strong>解释：</strong>上面是由数组 [0,1,0,2,1,0,1,3,2,1,2,1] 表示的高度图，在这种情况下，可以接 6 个单位的雨水（蓝色部分表示雨水）。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>height = [4,2,0,3,2,5]
<strong>输出：</strong>9
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>n == height.length</code></li>
	<li><code>1 &lt;= n &lt;= 2 * 10<sup>4</sup></code></li>
	<li><code>0 &lt;= height[i] &lt;= 10<sup>5</sup></code></li>
</ul>

##### 解题思路

先求所有柱子的高度和 `sum_pillars`，再从左到右计算每个位置的左侧最高柱 `leftMax`，把这些值累加得到 `sum_left`；从右到左计算每个位置的右侧最高柱 `rightMax`，把这些值累加得到 `sum_right`。

可以把整个高度图看成一个高度为 `max_height`、宽度为 `heightSize` 的大长方形。把它划分为柱子、雨水和空白三部分后，可以得到：

```text
雨水 = sum_left + sum_right - sum_pillars - max_height × heightSize
```

<p><img alt="把整个区域划分为柱子、雨水和空白，红框表示高度乘以宽度的完整长方形" src="/assets/img/posts/rainwater-dp-1.webp" loading="lazy"></p>

<p><img alt="正向遍历得到 leftMax，反向遍历得到 rightMax，重叠后得到可接雨水总量" src="/assets/img/posts/rainwater-dp-2.webp" loading="lazy"></p>

在两个方向的最大高度叠加后，每个位置重复计算了柱子本身和大长方形的公共部分，因此把 `sum_pillars` 和 `max_height × heightSize` 减去即可得到真正的雨水量。中间结果可能超过 `int` 范围，所以最终计算使用 `long long`。

##### 我的作答

```c
int trap(int* height, int heightSize) {
    // 先统计所有柱子的高度和。
    int sum_pillars = 0;
    for (int i = 0; i < heightSize; i++)
    {
        sum_pillars += height[i];
    }

    int max_height = 0;
    int cur_max = 0;
    int sum_left = 0;

    // 从左到右求每个位置的 leftMax，并累加。
    for (int i = 0; i < heightSize; i++)
    {
        if (height[i] > cur_max)
        {
            cur_max = height[i];
        }
        sum_left += cur_max;
    }
    max_height = cur_max;

    // 从右到左求每个位置的 rightMax，并累加。
    cur_max = 0;
    int sum_right = 0;
    for (int i = heightSize - 1; i >= 0; i--)
    {
        if (height[i] > cur_max)
        {
            cur_max = height[i];
        }
        sum_right += cur_max;
    }

    // 中间结果可能超过 int 范围，因此使用 long long 计算。
    long long result = 0;
    result = (long long)sum_left + sum_right - sum_pillars - (max_height * heightSize);

    return (int)result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n)`。分别进行一次正向遍历和一次反向遍历。
- 空间复杂度：`O(1)`。只使用常数个累计变量，没有创建左右最大值数组。

---

#### <span id="leetcode-3500"></span>29. 力扣 3500：将数组分割为子数组的最小代价

**题号：** 3500<br>
**题目：** 将数组分割为子数组的最小代价<br>
**难度：** 困难

##### 题目要求

<p>给你两个长度相等的整数数组 <code>nums</code> 和 <code>cost</code>，和一个整数 <code>k</code>。</p>

<p>你可以将 <code>nums</code> 分割成多个子数组。第 <code>i</code> 个子数组由元素 <code>nums[l..r]</code> 组成，其代价为：</p>

<ul>
	<li><code>(nums[0] + nums[1] + ... + nums[r] + k * i) * (cost[l] + cost[l + 1] + ... + cost[r])</code>。</li>
</ul>

<p><strong>注意</strong>，<code>i</code> 表示子数组的顺序：第一个子数组为 <code>1</code>，第二个为 <code>2</code>，依此类推。</p>

<p>返回通过任何有效划分得到的 <strong>最小总代价</strong>。</p>

<p><strong>子数组</strong> 是一个连续的 <strong>非空</strong> 元素序列。</p>

<p>&nbsp;</p>

<p><strong class="example">示例 1：</strong></p>

<pre>
<strong>输入：</strong>nums = [3,1,4], cost = [4,6,6], k = 1
<strong>输出：</strong>110
<strong>解释：</strong>
将 nums 分割为子数组 [3, 1] 和 [4]，得到最小总代价。
第一个子数组 [3,1] 的代价是 (3 + 1 + 1 * 1) * (4 + 6) = 50。
第二个子数组 [4] 的代价是 (3 + 1 + 4 + 1 * 2) * 6 = 60。
</pre>

<p><strong class="example">示例 2：</strong></p>

<pre>
<strong>输入：</strong>nums = [4,8,5,1,14,2,2,12,1], cost = [7,2,8,4,2,2,1,1,2], k = 7
<strong>输出：</strong>985
<strong>解释：</strong>
将 nums 分割为子数组 [4, 8, 5, 1]，[14, 2, 2] 和 [12, 1]，得到最小总代价。
第一个子数组 [4, 8, 5, 1] 的代价是 (4 + 8 + 5 + 1 + 7 * 1) * (7 + 2 + 8 + 4) = 525。
第二个子数组 [14, 2, 2] 的代价是 (4 + 8 + 5 + 1 + 14 + 2 + 2 + 7 * 2) * (2 + 2 + 1) = 250。
第三个子数组 [12, 1] 的代价是 (4 + 8 + 5 + 1 + 14 + 2 + 2 + 12 + 1 + 7 * 3) * (1 + 2) = 210。
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li><code>1 &lt;= nums.length &lt;= 1000</code></li>
	<li><code>cost.length == nums.length</code></li>
	<li><code>1 &lt;= nums[i], cost[i] &lt;= 1000</code></li>
	<li><code>1 &lt;= k &lt;= 1000</code></li>
</ul>

##### 思路

先用前缀和 `sumnums`、`sumcost`，使任意区间 `[i, p - 1]` 的 `nums` 和与 `cost` 和都能在 `O(1)` 时间内取得。

定义 `dp[i]` 为从下标 `i` 开始分割数组时的最小代价。枚举第一段的结束位置 `p`，当前段按“第一段”计算，即其号码部分使用 `k`；而后续每一段的序号都会整体加一，因此后缀所有元素还要额外承担 `k * (sumcost[n] - sumcost[p])`。把当前段代价、序号顺延代价和 `dp[p]` 相加，取最小值即可。

##### 我的作答

```c
long long minimumCost(int* nums, int numsSize, int* cost, int costSize, int k) {
    // 前缀和：sumnums[p] 表示 nums[0..p-1] 之和，
    // sumcost[p] 表示 cost[0..p-1] 之和。
    long long *sumnums = (long long *)malloc(sizeof(long long) * (numsSize + 1));
    long long *sumcost = (long long *)malloc(sizeof(long long) * (costSize + 1));
    sumnums[0] = 0;
    sumcost[0] = 0;
    for (int i = 1; i < numsSize + 1; i++)
    {
        sumnums[i] = sumnums[i - 1] + nums[i - 1];
        sumcost[i] = sumcost[i - 1] + cost[i - 1];
    }

    // dp[i] 表示从 i 开始划分时能得到的最小总代价。
    long long *dp = (long long *)malloc(sizeof(long long) * (numsSize + 1));
    dp[numsSize] = 0;
    for (int i = numsSize - 1; i >= 0; i--)
    {
        long long best = LLONG_MAX;

        // p 是当前第一段 [i, p - 1] 的结束位置（不包含 p）。
        for (int p = i + 1; p <= numsSize; p++)
        {
            long long segmentcost = (sumnums[p] + k) * (sumcost[p] - sumcost[i]);

            // 后续每一段的编号都会多 1，因此要给后缀的 cost 总和再加一份 k。
            long long changecost = k * (sumcost[numsSize] - sumcost[p]);
            long long temp = segmentcost + changecost + dp[p];
            if (temp < best)
            {
                best = temp;
            }

            dp[i] = best;
        }
    }

    long long result = dp[0];
    return result;
}
```

##### 复杂度分析

- 时间复杂度：`O(n²)`。状态数为 `n`，每个状态枚举后续所有切分点。
- 空间复杂度：`O(n)`。使用两个前缀和数组和一个动态规划数组。
