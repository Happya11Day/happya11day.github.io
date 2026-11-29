// 顺序表应用题：保留原代码的思路和逻辑，仅补充注释。
#include "Seqlist.cpp"

// 01. 删除最小值，并通过 e 带回被删元素的值。
bool DeleMin(Seqlist& L, int& e)
{
	if (L.length == 0)
	{
		return false; // 空表没有最小值，直接返回失败标志
	}

	e = L.data[0]; // e 既保存当前找到的最小值，也作为函数的结果返回
	int pos = 0;    // pos 指向当前最小值在数组中的下标
	for (int i = 1; i < L.length; i++)
	{
		if (L.data[i] < e)
		{
			e = L.data[i]; // 找到更小的元素，更新最小值

			pos = i; // 同时记录这个最小值的下标，最后才能准确删除它
		}
	}

	// 用最后一个元素覆盖最小值。若最小值原本就是最后一个元素，
	// 这里相当于把元素写回自身，不会影响结果。
	L.data[pos] = L.data[L.length - 1];
	L.length--; // 最后一个元素已经填入空位，顺序表长度减一
	return true;
}

// 02. 将顺序表原地逆置。
void Reverse(Seqlist& L)
{
	int temp;
	// 每次同时交换左右对称位置，因此只遍历前一半即可。
	for (int i = 0; i < L.length / 2; i++)
	{
		// 下标 i 的对称位置是 L.length - i - 1。
		// 先把左侧元素暂存起来，再完成左右交换。
		temp = L.data[i];
		L.data[i] = L.data[L.length - i - 1];
		L.data[L.length - i - 1] = temp;
	}
}

// 03. 删除所有值为 x 的元素。
void DelX(Seqlist& L, int x)
{
	// k 既是下一个保留元素的写入位置，也是已经保留的元素个数。
	// 由于 k 始终不会超过正在扫描的 i，写回不会破坏尚未读取的元素。
	int k = 0;
	for (int i = 0; i < L.length; i++)
	{
		if (L.data[i] != x)
		{
			L.data[k] = L.data[i]; // 不等于 x，保留并写到前面
			k++;                  // 准备写入下一个保留元素
		}

	}
	L.length = k; // k 最终就是删除后剩下的元素个数
}

// 04. 删除值在 s 和 t 之间的元素。
bool Del_s_t(Seqlist& L, int s, int t)
{

	// k 记录前面已经删除的元素个数，也等于后续保留元素需要前移的距离。
	int k = 0;
	if (L.length == 0 || s >= t)
	{
		return false; // 空表没有元素可删；s >= t 不构成合法区间
	}
	for (int i = 0; i < L.length; i++)
	{
		if (L.data[i]>=s && L.data[i]<=t)
		{
			k++; // 当前元素在闭区间 [s, t] 内，跳过它并让前移距离增加
		}
		else
		{
			// 当前元素需要保留。它前面已经有 k 个元素被删除，
			// 所以把它向左移动 k 个位置，紧凑到已删除元素留下的空位中。
			L.data[i - k] = L.data[i];
		}
	
	}

	L.length -= k; // 删除 k 个元素后更新表长
	return true;
}

// 05. 删除有序顺序表中的重复元素。
bool DeleSame(Seqlist& L)
{
	if (L.length == 0)
	{
		return false; // 空表没有可比较的元素
	}
	int i, j;
	// i 指向最后一个确认不重复的元素，j 向后寻找新的不同值。
	// 有序表中所有相同元素都会相邻，因此只需比较 data[i] 与 data[j]。
	for (i = 0, j = 1; j < L.length; j++)
	{
		if (L.data[i] != L.data[j])
		{
			// 发现新值：先把 i 移到下一个保留位置，再复制新值。
			L.data[++i] = L.data[j];
		}
	}
	L.length = i + 1; // 下标 0 到 i 是去重后保留下来的全部元素
	return true;
}


// 06. 合并两个有序顺序表，结果由 C 带回。
bool Merge(Seqlist A, Seqlist B, Seqlist& C)
{
	if (A.length + B.length > C.Maxsize)
	{
		return false; // 结果表容量不足
	}

	// i、j 分别扫描 A、B，k 是结果表 C 的下一个写入位置。
	int i = 0, j = 0, k = 0;

	// 两表都还有元素时，每次把当前较小的元素放入 C。
	while (i < A.length && j < B.length)
	{
		if (A.data[i] < B.data[j])
		{
			C.data[k++] = A.data[i++]; // A 的当前元素较小，先取 A
		}
		else
		{
			C.data[k++] = B.data[j++]; // B 当前元素较小或相等，先取 B
		}
	}

	// 一个表遍历完后，另一个表可能还剩一段连续元素。
	// 由于两个输入表本来就是有序的，直接依次复制即可保持整体有序。
	while (i < A.length)
	{
		C.data[k++] = A.data[i++];
	}
	while (j < B.length)
	{
		C.data[k++] = B.data[j++];
	}

	C.length = k; // C 的长度等于实际写入的元素个数
	return true; 
}


typedef int datatype;
int m = 3, n = 7; // 前 m 个元素和后 n 个元素分别构成两个线性表
datatype* A = (datatype*)malloc(sizeof(datatype) * (m + n));

// 逆置数组的闭区间 [left, right]，right 是最后一个元素的下标。
void Reversebetter(datatype A[], int left, int right, int arraysize)
{
	if (left >= right || right > arraysize)
	{
		return; // 区间为空/只有一个元素，或右端点超出约定范围
	}
	int mid = (right + left) / 2; // 区间的中点下标

	// 第 i 次交换一对对称位置：
	// A[left + i] <-> A[right - i]。
	for (int i = 0; i <= mid - left; i++)
	{
		datatype temp = A[left + i];
		A[left + i] = A[right - i];
		A[right - i] = temp;
	}
}

// 07. 通过三次逆置交换数组中的前 m 个元素和后 n 个元素。
void Exchange(datatype A[], int left, int right, int arraysize)
{
	// 设原数组为 A + B，其中 A 有 m 个元素、B 有 n 个元素。
	// 1. 整体逆置后得到 B^R + A^R。
	Reversebetter(A, 0, m + n - 1, arraysize);

	// 2. 逆置前 n 个元素，把 B^R 恢复成 B。
	Reversebetter(A, 0, n - 1,arraysize);

	// 3. 逆置后 m 个元素，把 A^R 恢复成 A。
	// 最终顺序变为 B + A，完成两个线性表的位置交换。
	Reversebetter(A, n, m + n - 1, arraysize);
}

// 08. 在递增有序数组中查找 x：
// 找到且不是最后一个元素时与后继交换；找不到时按顺序插入。
void SearchExchangeInsert(datatype A[], datatype x)
{
	int low = 0, high = n - 1, mid, i;
	while (low <= high)
	{
		mid = (low + high) / 2; // 取当前查找区间的中点
		if (A[mid] == x)
		{
			break; // 找到 x，此时 mid 指向它的位置
		}
		else if (A[mid] < x)
		{
			low = mid + 1; // x 只可能在右半区
		}
		else
		{
			high = mid - 1; // x 只可能在左半区
		}
	}
	// 找到 x 且它不是最后一个元素时，与后继元素交换。
	// 若 x 已经在末尾，后面没有后继元素，不需要交换。
	if (A[mid] == x && mid != n - 1)
	{
		datatype t = A[mid];
		A[mid] = A[mid + 1];
		A[mid + 1] = t;
	}
	// 没有找到时，low > high，插入位置正好是 high + 1。
	// 从后往前移动，避免覆盖尚未移动的元素。
	if (low > high)
	{
		for (i = n - 1; i > high; i--)
		{
			A[i + 1] = A[i];
		}
		A[i + 1] = x;
	}
}

// 09. 输出三个等长、严格递增数组中的公共元素。
void Samekey(int A[], int B[], int C[], int n)
{
	int i = 0, j = 0, k = 0;
	// 三个指针都仍在数组范围内时继续扫描。
	while (i < n && j < n && k < n)
	{
		if (A[i] == B[j] && B[j] == C[k])
		{
			cout << A[i] << endl; // 三个指针的值相同，逐行输出公共元素
			i++; j++; k++;       // 三个序列均已越过该值，同时后移
		}
		else
		{
			// 当前最大值是三个位置中最后一个需要追上的值。
			int maxNum = max(A[i], max(B[j], C[k]));
			// 小于最大值的元素不可能再与另外两个当前值构成公共元素，
			// 因此只推进这些下标，保留等于最大值的序列位置。
			if (A[i] < maxNum)i++;
			if (B[j] < maxNum)j++;
			if (C[k] < maxNum)k++;
		}
	}
}

// 10. 逆置数组闭区间 [from, to]。
void REverse(int R[], int from, int to)
{
	int i, temp;
	// 闭区间 [from, to] 的元素成对交换，遍历其长度的一半。
	for (i = 0; i < (to - from + 1) / 2; i++)
	{
		temp = R[from + i];
		R[from + i] = R[to - i];
		R[to - i] = temp;
	}

}

// 10. 通过三次逆置，将数组循环左移 p 个位置。
void Converse(int R[], int n, int p)
{
	REverse(R, 0, p - 1); // 逆置前 p 个元素 a
	REverse(R, p, n - 1); // 逆置剩余 n-p 个元素 b
	REverse(R, 0, n - 1); // 逆置整个数组，得到 ba
}

// 11. 求两个长度为 n 的升序数组共同的中位数。
int M_Search(int A[], int B[], int n)
{
	int s1, d1, m1, s2, d2, m2;
	s1 = 0; d1 = n - 1; // A 的当前保留区间
	s2 = 0; d2 = n - 1; // B 的当前保留区间
	while (s1 != d1 || s2 != d2)
	{
		m1 = (s1 + d1) / 2; // A 的当前中位数下标
		m2 = (s2 + d2) / 2; // B 的当前中位数下标
		if (A[m1] == B[m2])
		{
			return A[m1]; // 两个中位数相等，直接得到答案
		}
		if (A[m1] < B[m2])
		{
			// 两段长度相同，区间长度的奇偶性也相同。
			if ((s1 + d1) % 2 == 0)
			{
				// 区间长度为奇数：保留 A 的中点及右半段，
				// 保留 B 的左半段及中点，两边舍弃数量相等。
				s1 = m1;
				d2 = m2;
			}
			else
			{
				// 区间长度为偶数：不保留 A 的中点和更小的一半，
				// B 保留左半段，两边各舍弃相同数量的元素。
				s1 = m1 + 1;
				d2 = m2;
			}
		}
		else
		{
			// 与上一分支对称：A 的中位数更大，舍弃 A 的右半段。
			if ((s1 + d1) % 2 == 0)
			{
				d1 = m1;
				s2 = m2;
			}
			else
			{
				d1 = m1;
				s2 = m2 + 1;
			}
		}
	}
	// 两个保留区间都只剩一个元素，较小者为合并序列的中位数。
	return A[s1] < B[s2] ? A[s1] : B[s2];
}

// 12. 先筛选候选主元素，再通过第二次扫描确认其出现次数。
int Majority(int A[], int n)
{
	int i, c, count = 1;
	c = A[0]; // 第一个元素作为初始候选主元素
	for (i = 1; i < n; i++)
	{
		if (A[i] == c)
		{
			count++; // 与候选值相同，支持数加一
		}
		else
		{
			if (count > 0)
			{
				count--; // 不同元素与候选值相互抵消
			}
			else
			{
				c = A[i]; // 旧候选已被抵消，换当前元素开始新一轮
				count = 1;
			}
		}
	}
	// 第一遍只得到候选值，必须重新统计它的实际出现次数。
	if (count > 0)
	{
		for (i = count = 0; i < n; i++)
		{
			if (A[i] == c)
			{
				count++;
			}
		}
	}
	if (count > n / 2)
	{
		return c; // 出现次数严格超过一半，确认是主元素
	}
	else
	{
		return -1; // 没有合法的主元素，按题目要求返回 -1
	}
}

// 13. 用辅助标记数组查找未出现的最小正整数。
int findMissMin(int A[], int n)
{
	int i, * B;
	B = (int*)malloc(sizeof(int) * n); // 为 1 到 n 准备标记位
	memset(B, 0, sizeof(int) * n);     // 初始时所有正整数都标记为未出现
	for (i = 0; i < n; i++)
	{
		// 只有 1 到 n 范围内的值能对应到 B 的合法下标。
		// 其他值不可能成为 1 到 n+1 中的最小缺失正整数。
		if (A[i] > 0 && A[i] <= n)
		{
			B[A[i] - 1] = 1;
		}
	}
	for (i = 0; i < n; i++)
	{
		if (B[i] == 0)
		{
			break; // 第一个未标记的位置对应最小缺失正整数
		}
	}
	return i + 1; // i=n 时返回 n+1
}

// 14. 计算三个升序数组所能组成三元组的最小距离。
#define INT_MAX 0x7fffffff
int abs_(int a)
{
	if (a < 0)
		return -a;
	else
		return a;
}

bool xls_min(int a, int b, int c)
{
	if (a <= b && a <= c)
		return true; // a 是当前三个数中的最小值（允许并列）
	return false;
}

int findminofTrip(int A[], int n, int B[], int m, int C[], int p)
{
	int i = 0, j = 0, k = 0, D_min = INT_MAX, D;
	// 任一数组越界后，三者都仍能选到元素的三元组已经枚举完毕。
	// 最小距离不可能小于零，因此得到零后可提前结束。
	while (i < n && j < m && k < p && D_min>0)
	{
		// 分别计算三组差的绝对值并求和。
		D = abs_(A[i] - B[j]) + abs_(B[j] - C[k]) + abs_(C[k] - A[i]);
		if (D < D_min)
			D_min = D; // 发现更小的三元组距离，更新答案

		// 推进最小值对应的下标，尝试缩小当前三元组的跨度。
		// 若存在并列最小值，按 A、B、C 的先后顺序推进一个即可。
		if (xls_min(A[i], B[j], C[k]))
			i++;
		else if (xls_min(B[j], C[k], A[i]))
			j++;
		else
			k++;
	}
	return D_min;
}

// 15. 逆序维护后缀最大值和最小值，计算每个 A[i] 对应的最大乘积。
void calMulMax(int A[], int res[], int n)
{
	int i, Max, Min;
	Max = Min = A[n - 1]; // 从最后一个元素开始维护后缀最大值和最小值
	for (i = n - 1; i >= 0; i--)
	{
		// 更新后，[i, n-1] 的最大值和最小值都已包含 A[i] 自身。
		if (A[i] > Max)
			Max = A[i];
		else if (A[i] < Min)
			Min = A[i];

		// 非负数乘后缀最大值最大；负数乘后缀最小值最大。
		if (A[i] >= 0)
			res[i] = A[i] * Max;
		else
			res[i] = A[i] * Min;
	}
}
