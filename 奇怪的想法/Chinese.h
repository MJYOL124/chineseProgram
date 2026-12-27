#pragma once
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// 布尔枚举：表示逻辑真假，也用作「是否换行」等开关参数
enum 布尔 {
	真 = true,
	假 = false,
};

/*
 * 中文基础类型约定
 * ----------------
 * 每个类型结构体都包含三个成员：
 *   值   —— 实际存放的数据，用「变量名.值 = 值」读写
 *   类型 —— 描述该变量类型的字符串常量
 *   指针 —— 指向自身「值」的指针
 *
 * 函数按值接收结构体，但通过「指针」修改调用者原变量的「值」，
 * 因此调用时无需写 &，例如：输入(a)、字符串转整形(n, s)。
 *
 * 所有函数均标记为 inline，可被多个 .cpp 文件安全包含。
 */

struct 短整型 {
	short 值 = 0;
	const string 类型 = "短整型";
	short* 指针 = &值;
};

struct 整形 {
	int 值 = 0;
	const string 类型 = "整形";
	int* 指针 = &值;
};

struct 长整型 {
	long long 值 = 0;
	const string 类型 = "长整型";
	long long* 指针 = &值;
};

struct 单精度浮点数 {
	float 值 = 0.0f;
	const string 类型 = "单精度浮点数";
	float* 指针 = &值;
};

struct 双精度浮点数 {
	double 值 = 0.0;
	const string 类型 = "双精度浮点数";
	double* 指针 = &值;
};

struct 布尔值 {
	bool 值 = false;
	const string 类型 = "布尔值";
	bool* 指针 = &值;
};

struct 字符串 {
	string 值;
	const string 类型 = "字符串";
	string* 指针 = &值;
};

/* ============ 字符串 -> 其他类型（安全版，返回「是否转换成功」） ============ */

inline 布尔 尝试字符串转短整型(短整型 目标, 字符串 源) {
	try {
		size_t 位置 = 0;
		int 临时 = stoi(源.值, &位置, 10);
		if (位置 != 源.值.size()) return 假;
		if (临时 < numeric_limits<short>::min() || 临时 > numeric_limits<short>::max()) return 假;
		*目标.指针 = static_cast<short>(临时);
		return 真;
	} catch (...) {
		return 假;
	}
}

inline 布尔 尝试字符串转整形(整形 目标, 字符串 源) {
	try {
		size_t 位置 = 0;
		int 结果 = stoi(源.值, &位置, 10);
		if (位置 != 源.值.size()) return 假;
		*目标.指针 = 结果;
		return 真;
	} catch (...) {
		return 假;
	}
}

inline 布尔 尝试字符串转长整型(长整型 目标, 字符串 源) {
	try {
		size_t 位置 = 0;
		long long 结果 = stoll(源.值, &位置, 10);
		if (位置 != 源.值.size()) return 假;
		*目标.指针 = 结果;
		return 真;
	} catch (...) {
		return 假;
	}
}

inline 布尔 尝试字符串转单精度浮点数(单精度浮点数 目标, 字符串 源) {
	try {
		size_t 位置 = 0;
		float 结果 = stof(源.值, &位置);
		if (位置 != 源.值.size()) return 假;
		*目标.指针 = 结果;
		return 真;
	} catch (...) {
		return 假;
	}
}

inline 布尔 尝试字符串转双精度浮点数(双精度浮点数 目标, 字符串 源) {
	try {
		size_t 位置 = 0;
		double 结果 = stod(源.值, &位置);
		if (位置 != 源.值.size()) return 假;
		*目标.指针 = 结果;
		return 真;
	} catch (...) {
		return 假;
	}
}

// 返回「转换是否成功」：即使结果是「假」，成功转换也返回「真」
inline 布尔 尝试字符串转布尔值(布尔值 目标, 字符串 源) {
	const string& 文本 = 源.值;
	if (文本 == "真" || 文本 == "true" || 文本 == "TRUE" || 文本 == "1") {
		*目标.指针 = true;
		return 真;
	}
	if (文本 == "假" || 文本 == "false" || 文本 == "FALSE" || 文本 == "0") {
		*目标.指针 = false;
		return 真;
	}
	return 假;
}

/* ============ 字符串 -> 其他类型（兼容原接口，失败时不修改目标） ============ */

inline void 字符串转短整型(短整型 目标, 字符串 源) { 尝试字符串转短整型(目标, 源); }
inline void 字符串转整形(整形 目标, 字符串 源) { 尝试字符串转整形(目标, 源); }
inline void 字符串转长整型(长整型 目标, 字符串 源) { 尝试字符串转长整型(目标, 源); }
inline void 字符串转单精度浮点数(单精度浮点数 目标, 字符串 源) { 尝试字符串转单精度浮点数(目标, 源); }
inline void 字符串转双精度浮点数(双精度浮点数 目标, 字符串 源) { 尝试字符串转双精度浮点数(目标, 源); }
inline void 字符串转布尔值(布尔值 目标, 字符串 源) { 尝试字符串转布尔值(目标, 源); }

/* ============ 其他类型 -> 字符串 ============ */

inline void 短整型转字符串(字符串 目标, 短整型 源) { *目标.指针 = to_string(源.值); }
inline void 整形转字符串(字符串 目标, 整形 源) { *目标.指针 = to_string(源.值); }
inline void 长整型转字符串(字符串 目标, 长整型 源) { *目标.指针 = to_string(源.值); }
inline void 单精度浮点数转字符串(字符串 目标, 单精度浮点数 源) { *目标.指针 = to_string(源.值); }
inline void 双精度浮点数转字符串(字符串 目标, 双精度浮点数 源) { *目标.指针 = to_string(源.值); }
inline void 布尔值转字符串(字符串 目标, 布尔值 源) { *目标.指针 = 源.值 ? "真" : "假"; }

/* ============ 输出：所有类型均可输出，第二个参数控制是否换行 ============ */

inline void 输出(字符串 内容, 布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) cout << endl;
}

inline void 输出(布尔 内容, 布尔 是否换行 = 假) {
	cout << (内容 ? "真" : "假");
	if (是否换行) cout << endl;
}

inline void 输出(布尔值 内容, 布尔 是否换行 = 假) {
	cout << (内容.值 ? "真" : "假");
	if (是否换行) cout << endl;
}

inline void 输出(短整型 内容, 布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) cout << endl;
}

inline void 输出(整形 内容, 布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) cout << endl;
}

inline void 输出(长整型 内容, 布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) cout << endl;
}

inline void 输出(单精度浮点数 内容, 布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) cout << endl;
}

inline void 输出(双精度浮点数 内容, 布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) cout << endl;
}

/* ============ 输入：所有类型均可输入，读取失败时重置为默认值 ============ */

inline void 重置输入状态() {
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

inline void 输入(字符串 变量) {
	if (!(cin >> *变量.指针)) {
		*变量.指针 = "";
		重置输入状态();
	}
}

inline void 输入一行(字符串 变量) {
	if (cin.peek() == '\n') cin.ignore();
	if (!getline(cin, *变量.指针)) {
		*变量.指针 = "";
		重置输入状态();
	}
}

inline void 输入(短整型 变量) {
	if (!(cin >> *变量.指针)) {
		*变量.指针 = 0;
		重置输入状态();
	}
}

inline void 输入(整形 变量) {
	if (!(cin >> *变量.指针)) {
		*变量.指针 = 0;
		重置输入状态();
	}
}

inline void 输入(长整型 变量) {
	if (!(cin >> *变量.指针)) {
		*变量.指针 = 0;
		重置输入状态();
	}
}

inline void 输入(单精度浮点数 变量) {
	if (!(cin >> *变量.指针)) {
		*变量.指针 = 0.0f;
		重置输入状态();
	}
}

inline void 输入(双精度浮点数 变量) {
	if (!(cin >> *变量.指针)) {
		*变量.指针 = 0.0;
		重置输入状态();
	}
}

inline void 输入(布尔值 变量) {
	string 文本;
	if (!(cin >> 文本)) {
		*变量.指针 = false;
		重置输入状态();
		return;
	}
	字符串 临时;
	临时.值 = 文本;
	尝试字符串转布尔值(变量, 临时);
}
