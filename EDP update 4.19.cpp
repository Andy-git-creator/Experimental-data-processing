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

static string read_line()
{
    string s;
    getline(cin, s);
    return s;
}

static bool parse_doubles(const string& line, vector<double>& out)
{
    out.clear();
    stringstream ss(line);
    double v;
    while (ss >> v) out.push_back(v);
    return !out.empty();
}

// ========== 功能 1：实验数据处理（均值 + 不确定度）==========
static void run_uncertainty()
{
    cout << "\n========== 实验数据处理（均值+不确定度） ==========\n";

    // 1) 输入数据
    vector<double> a;
    while (true)
    {
        cout << "请输入一组测量数据（空格分隔，回车结束）：\n> ";
        string line = read_line();

        if (!parse_doubles(line, a) || a.size() < 2)
        {
            cout << "输入无效：至少输入 2 个数字。\n";
            continue;
        }
        break;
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

    // 2) 输入仪器误差 delta（回车默认 0.02）
    double delta = 0.02;
    while (true)
    {
        cout << "\n请输入仪器误差 Δ（直接回车默认 0.02）：\n> ";
        string dl = read_line();
        if (dl.empty()) break;

        stringstream dss(dl);
        double v;
        if (dss >> v && v >= 0.0)
        {
            delta = v;
            break;
        }
        cout << "输入无效：Δ 需要是非负数字（例如 0.02）。\n";
    }

    // 3) 选择 c（回车默认 1）
    int type = 1;
    while (true)
    {
        cout << "\n请选择 c 的取值（直接回车默认选 1）：\n";
        cout << "  1) 均匀分布：c = sqrt(3)（如米尺/卡尺）\n";
        cout << "  2) 正态分布：c = 3      （如物理天平）\n";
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
        cout << "输入无效：请输入 1 或 2（或直接回车使用默认）。\n";
    }

    double c;
    if (type == 1) c = sqrt(3.0);
    else if (type == 2) c = 3.0;
    else
    {
        cout << "输入无效，默认按均匀分布处理：c = sqrt(3)\n";
        c = sqrt(3.0);
    }

    // 计算
    double uj = delta / c;
    double U = sqrt(SAbar * SAbar + uj * uj);
    double E = (Abar != 0.0) ? (U / fabs(Abar) * 100.0) : 0.0;

    int decU = decimals_for_U(U);
    double U_out = round_to_decimals(U, decU);
    double Abar_out = round_to_decimals(Abar, decU);

    // 输出
    cout << "\n========== 计算结果 ==========\n";
    cout << "n = " << n << "\n";

    cout << fixed << setprecision(6);
    cout << "平均值 X_bar = " << Abar << "\n";
    cout << "A类不确定度 SA(X_bar) = " << SAbar << "\n";
    cout << "B类不确定度 u_j = " << uj << "\n";
    cout << "合成不确定度 U = " << U << "\n";

    cout << fixed << setprecision(decU);
    cout << "结果表达：A = " << Abar_out << " ± " << U_out << "\n";

    cout << fixed << setprecision(2);
    cout << "相对不确定度 E = " << E << "%\n";

    cout << "P = 0.683\n";
}

// ========== 功能 2：最小二乘拟合 y = a x + b ==========
// 输入一行：x1 y1 x2 y2 x3 y3 ...
static void run_linear_fit()
{
    cout << "\n========== 最小二乘法拟合 y=ax+b ==========\n";
    cout << "请输入点数据：x1 y1 x2 y2 x3 y3 ...（空格分隔，至少2对点）\n";
    cout << "> ";

    vector<double> v;
    while (true)
    {
        string line = read_line();
        if (!parse_doubles(line, v) || v.size() < 4 || (v.size() % 2 != 0))
        {
            cout << "输入无效：需要偶数个数字且至少 4 个（例如：0 1 1 3 2 5）。\n> ";
            continue;
        }
        break;
    }

    int n = (int)v.size() / 2;
    vector<double> xs(n), ys(n);
    for (int i = 0; i < n; i++)
    {
        xs[i] = v[2 * i];
        ys[i] = v[2 * i + 1];
    }

    // 计算 a, b
    double sumx = 0.0, sumy = 0.0, sumxx = 0.0, sumxy = 0.0;
    for (int i = 0; i < n; i++)
    {
        sumx += xs[i];
        sumy += ys[i];
        sumxx += xs[i] * xs[i];
        sumxy += xs[i] * ys[i];
    }

    double denom = n * sumxx - sumx * sumx;
    if (fabs(denom) < 1e-12)
    {
        cout << "无法拟合：所有 x 可能相同，导致分母为 0。\n";
        return;
    }

    double a = (n * sumxy - sumx * sumy) / denom;
    double b = (sumy - a * sumx) / n;

    // 计算 R^2
    double ybar = sumy / n;
    double ss_tot = 0.0, ss_res = 0.0;
    for (int i = 0; i < n; i++)
    {
        double yhat = a * xs[i] + b;
        ss_res += (ys[i] - yhat) * (ys[i] - yhat);
        ss_tot += (ys[i] - ybar) * (ys[i] - ybar);
    }
    double r2 = (ss_tot > 0.0) ? (1.0 - ss_res / ss_tot) : 1.0;

    cout << "\n========== 拟合结果 ==========\n";
    cout << fixed << setprecision(8);
    cout << "n = " << n << "\n";
    cout << "a = " << a << "\n";
    cout << "b = " << b << "\n";
    cout << "拟合方程：y=" << a << "*x+" << b << "\n";
    cout << "R^2 = " << r2 << "\n";
}

int main()
{
    cout << "========== 首页 ==========\n";

    while (true)
    {
        cout << "\n请选择功能（输入序号后回车）：\n";
        cout << "  1) 实验数据处理（均值+不确定度）\n";
        cout << "  2) 最小二乘拟合\n";
        cout << "  0) 退出\n";
        cout << "> ";

        string line = read_line();
        int choice = -1;
        {
            stringstream ss(line);
            ss >> choice;
        }

        if (choice == 1)
        {
            run_uncertainty();
        }
        else if (choice == 2)
        {
            run_linear_fit();
        }
        else if (choice == 0)
        {
            cout << "已退出。\n";
            break;
        }
        else
        {
            cout << "输入无效，请输入 0/1/2。\n";
        }
    }

    return 0;
}
