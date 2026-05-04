#include <iostream>
#include <iomanip>
using namespace std;

// 判断闰年
bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// 每月天数
int daysInMonth(int y, int m) {
    int d[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m];
}

// 计算 y年m月1日 是星期几（蔡勒公式：0=日 1=一 ... 6=六）
int weekday(int y, int m) {
    if (m <= 2) { y--; m += 12; }
    int c = y / 100;
    y %= 100;
    int w = (y + y / 4 + c / 4 - 2 * c + 26 * (m + 1) / 10 + 1 - 1) % 7;
    return (w + 7) % 7;
}

// 打印单个月份
void printMonth(int y, int m) {
    const char* monthName[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    cout << "\n     " << monthName[m] << " " << y << "\n";
    cout << " Sun Mon Tue Wed Thu Fri Sat\n";

    int w = weekday(y, m);
    int days = daysInMonth(y, m);

    // 前置空格
    for (int i = 0; i < w; i++)
        cout << "    ";

    for (int d = 1; d <= days; d++) {
        cout << setw(4) << d;
        if ((w + d) % 7 == 0) cout << "\n";
    }
    cout << "\n";
}

int main() {
    int y, m;
    cout << "输入年份: ";
    cin >> y;
    cout << "输入月份 (0=全年): ";
    cin >> m;

    if (m >= 1 && m <= 12)
        printMonth(y, m);
    else
        for (m = 1; m <= 12; m++)
            printMonth(y, m);

    return 0;
}
