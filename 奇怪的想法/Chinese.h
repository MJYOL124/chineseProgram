#pragma once
#include<iostream>
#include<string>
using namespace std;

enum 布尔 {
	真 = true,
	假 = false,
};

struct 整形
{
	int 值;
	const string 类型 = "整形";
	int* 指针 = &值;
};

struct 单精度浮点数
{
	float 值;
	const string 类型 = "单精度浮点数";
	float* 指针 = &值;
};

struct 双精度浮点数
{
	double 值;
	const string 类型 = "双精度浮点数";
	double* 指针 = &值;
};

struct 长整型
{
	long long 值;
	const string 类型 = "长整形";
	long long* 指针 = &值;
};

struct 布尔值
{
	bool 值;
	const string 类型 = "布尔值";
	bool* 指针 = &值;
};

struct 字符串
{
	string 值;
	const string 类型 = "字符串";
	string* 指针 = &值;
};

struct 短整型 
{
	short 值;
	const string 类型 = "短整型";
	short* 指针 = &值;
};

void 输出(字符串 内容,布尔 是否换行 = 假) {
	cout << 内容.值;
	if (是否换行) {
		cout << endl;
	}
	return;
}

void 输入(字符串 变量) {
	cin >> *变量.指针;
	return;
}

void 字符串转整形(整形 整形变量, 字符串 需要转换的值) {
	*整形变量.指针 = stoi(需要转换的值.值);
	return;
}

void 整形转字符串(字符串 字符串变量, 整形 需要转换的值) {
	*字符串变量.指针 = to_string(需要转换的值.值);
	return;
}

void 单精度浮点数转字符串(字符串 字符串变量, 单精度浮点数 需要转换的值) {
	*字符串变量.指针 = to_string(需要转换的值.值);
	return;
}

void 双精度浮点数转字符串(字符串 字符串变量, 双精度浮点数 需要转换的值) {
	*字符串变量.指针 = to_string(需要转换的值.值);
	return;
}

void 短整型转字符串(字符串 字符串变量, 短整型 需要转换的值) {
	*字符串变量.指针 = to_string(需要转换的值.值);
}
