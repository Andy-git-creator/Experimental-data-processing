#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

static double round_to_decimals(double x, int decimals)
{
    double p = pow(10.0, decimals);
    return floor(x * p + 0.5) / p;
}

static int decimals_for_U(double U)
{
    U = fabs(U);
    if (U == 0.0) return 6;

    double e = floor(log10(U));
    double m = U / pow(10.0, e);

    int sig = (m < 3.0) ? 2 : 1;
    int decimals = (int)(sig - 1 - e);
    if (decimals < 0) decimals = 0;
    return decimals;
}

// C++98/03 兼容：用普通函数替代 lambda
static string read_line()
{
    string s;
    getline(cin, s);
    return s;
}

int main()
{
    cout << "========== 实验数据处理 ==========" << endl;

    cout << "请输入一组测量数据（用空格分隔，回车结束）:" << endl;
    cout << "> ";
    string line = read_line();

    stringstream ss(line);
    vector<double> a;
    double x;
    while (ss >> x) a.push_back(x);

    if (a.size() < 2)
    {
        cout << "输入至少需要 2 个数据。" << endl;
        return 0;
    }

    int n = (int)a.size();

    // 平均值
    double sum = 0.0;
    for (int i = 0; i < n; i++) sum += a[i];
    double Abar = sum / n;

    // A类不确定度
    double s2 = 0.0;
    for (int i = 0; i < n; i++)
    {
        double d = a[i] - Abar;
        s2 += d * d;
    }
    double SAbar = sqrt(s2 / (n * (n - 1.0)));

    // 输入仪器误差 delta：允许回车默认 0.02
    double delta = 0.02;
    while (true)
    {
        cout << "\n请输入仪器误差 Δ（直接回车默认 0.02）:" << endl;
        cout << "> ";
        string dl = read_line();

        if (dl.empty()) break; // 使用默认值

        stringstream dss(dl);
        double v;
        if (dss >> v && v >= 0.0)
        {
            delta = v;
            break;
        }
        cout << "输入无效：Δ 需要是非负数字（例如 0.02）。" << endl;
    }

    // 选择c：允许回车默认 1
    int type = 1;
    while (true)
    {
        cout << "\n请选择 c 的取值（直接回车默认选 1 均匀分布）:" << endl;
        cout << "  1) 均匀分布：c = sqrt(3)（如米尺/卡尺）" << endl;
        cout << "  2) 正态分布：c = 3      （如物理天平）" << endl;
        cout << "> ";

        string tl = read_line();
        if (tl.empty()) break;

        stringstream tss(tl);
        int v;
        if (tss >> v && (v == 1 || v == 2))
        {
            type = v;
            break;
        }
        cout << "输入无效：请输入 1 或 2（或直接回车使用默认）。" << endl;
    }

    double c;
    if (type == 1) c = sqrt(3.0);
    else if (type == 2) c = 3.0;
    else
    {
        cout << "输入无效，默认按均匀分布处理：c = sqrt(3)" << endl;
        c = sqrt(3.0);
    }

    double uj = delta / c;
    double U = sqrt(SAbar * SAbar + uj * uj);
    double E = (Abar != 0.0) ? (U / fabs(Abar) * 100.0) : 0.0;

    int decU = decimals_for_U(U);
    double U_out = round_to_decimals(U, decU);
    double Abar_out = round_to_decimals(Abar, decU);

    cout << "\n========== 计算结果 ==========" << endl;
    cout << "n = " << n << endl;

    cout << fixed << setprecision(6);
    cout << "平均值 X? = " << Abar << endl;
    cout << "A类不确定度 =" << SAbar << endl;
    cout << "B类不确定度 =" << uj << endl;
    cout << "总不确定度 U=" << U << endl;

    cout << fixed << setprecision(decU);
    cout << "结果表达：A = " << Abar_out << " ± " << U_out << endl;

    cout << fixed << setprecision(2);
    cout << "相对不确定度 E = " << E << "%" << endl;

    cout << "P = 0.683" << endl;
    return 0;
}
