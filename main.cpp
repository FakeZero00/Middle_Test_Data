#include <iostream>
#include <fstream>
#include <vector>
#include <ranges>
#include <chrono>
#include <algorithm>
#include "XString.h"
using namespace std;

extern bool lookup;

int main() {

	//lookup = true;
	vector<XString> v;
	v.resize(11'0000);
	//lookup = false;

	ifstream in{ "시험.dat", ios::binary };
	if (not in)
	{
		cout << "파일이 존재하지 않습니다." << endl;
		return 2022182034;
	}

	for (XString& s : v | views::take(10'0000)){
		in.read((char*)&s, sizeof(XString) - s.sizep());
		in.seekg(s.sizep(), ios::cur);
	}

	for (XString& s : v | views::take(10'0000)) {
		s.strRead(in);
	}

	auto start = chrono::high_resolution_clock::now();
	sort(v.begin(), v.end(), [](const XString& a, const XString& b) {
		return a.toString() < b.toString();
	});
	auto stop = chrono::high_resolution_clock::now();
	auto duration = chrono::duration_cast<chrono::milliseconds>(stop - start);
	cout << "sort 걸린 시간: " << duration << endl;

	v[9'9999].show();
}