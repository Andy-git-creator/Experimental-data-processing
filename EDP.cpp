//Github:Andy-git-creator
 
#include<iostream>
#include<vector>
#include<string>
#include<sstream>
#include<cmath>
#include<iomanip>
#include<algorithm>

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

int main()
{
	cout << "========== 实验数据处理 ==========" << endl; 
    cout << "请输入一组测量数据（用空格分隔，回车结束）:" << endl;
    string line;
    getline(cin, line);

    stringstream ss(line);
    vector<double> a;
    double x;
    while (ss >> x) a.push_back(x);

    if (a.size() < 2)
	{
        cout << "至少需要2个数据！"<<endl;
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

    // 输入Δ仪
    double delta;
    cout << "请输入仪器误差Δ仪（默认输入0.02）：" << endl;
    cin >> delta;

    // 选择c
    cout << "请选择c的取值："<<endl;
    cout << "1) 均匀分布：c=sqrt(3)（如米尺/卡尺）" << endl;
    cout << "2) 正态分布：c=3（如物理天平）" << endl;
    cout << "请输入1或2：";

    int type;
    cin >> type;

    double c;
    if (type == 1) c = sqrt(3.0);
    else if (type == 2) c = 3.0;
    else
	{
        cout << "输入无效，默认按均匀分布处理：c=sqrt(3)" << endl;
        c = sqrt(3.0);
    }

    double uj = delta / c;
    double U = sqrt(SAbar * SAbar + uj * uj);
    double E = (Abar != 0.0) ? (U / fabs(Abar) * 100.0) : 0.0;

    int decU = decimals_for_U(U);
    double U_out = round_to_decimals(U, decU);
    double Abar_out = round_to_decimals(Abar, decU);

    cout << "========== 计算结果 ==========" << endl;
    cout << "n = " << n << endl;

    cout << fixed << setprecision(6);
    cout << "平均值 X=" << Abar << endl;
    cout << "A类不确定度 =" << SAbar << endl;
    cout << "B类不确定度 =" << uj << endl;
    cout << "总不确定度 U=" << U << endl;

    cout << fixed << setprecision(decU);
    cout << "A = " << Abar_out << "±" << U_out << endl;

    cout << fixed << setprecision(2);
    cout << "相对不确定度 E = " << E << "%" << endl;

    cout << "P = 0.683" << endl;
    return 0;
}
