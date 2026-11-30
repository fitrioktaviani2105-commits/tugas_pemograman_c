#include <iostream>
using namespace std;

int fpb(int a, int b) {
	while (b != 0) {
		int sisa = a % b;
		a = b;
		b = sisa;
	}
	
	return a;
}

long long kpk(int a, int b) {
	return (long long)(a / fpb(a, b)) * b; // bagi dulu sebelum kali
}

int main() {
	int a, b;
	cin >> a >> b;
	
	cout << "FPB : " << fpb(a, b) << "\n";
	cout << "KPK : " << kpk(a, b) << "\n";
	
	return 0;
}