#include <iostream>
#include <string>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int N = 5;

    cout << "Введите строку цен : ";
    string line, str;
    getline(cin, line);
    for (unsigned char c : line)
        if (c > 32)
            str += c;

    string maxid;
    int maxc = 0;

    cout << "Введите " << N << " заказов от столовых:\n";
    for (int i = 0; i < N && getline(cin, line); ++i) {
        string ord;
        for (unsigned char c : line)
            if (c > 32)
                ord += c;

        int sk = (int)ord.find(')');
        if (sk == (int)string::npos || sk <= 0) 
            continue;
        string id = ord.substr(0, sk);

        int c = 0, k = 0;
        for (int j = sk + 1; j < (int)ord.size(); j = k + 1) {
            k = (int)ord.find(',', j);
            if (k == (int)string::npos) 
                k = (int)ord.size();

            int dv = (int)ord.find(':', j);
            if (dv != (int)string::npos && dv < k && dv > j) {
                string name = ord.substr(j, dv - j);
                int kg = 0;
                for (int m = dv + 1; m < k; ++m) {
                    if (ord[m] >= '0' && ord[m] <= '9')
                        kg = kg * 10 + (ord[m] - '0');
                    else
                        break;
                }

                int j1 = (int)str.find(name + ":");
                if (j1 != (int)string::npos) {
                    int dv1 = j1 + (int)name.size() + 1;
                    int k1 = (int)str.find(',', dv1);
                    if (k1 == (int)string::npos)
                        k1 = (int)str.size();

                    int pr = 0;
                    for (int n = dv1; n < k1; ++n) {
                        if (str[n] >= '0' && str[n] <= '9')
                            pr = pr * 10 + (str[n] - '0');
                        else
                            break;
                    }
                    c += kg * pr;
                }
            }
        }
        if (c > maxc) {
            maxc = c;
            maxid = id;
        }
        else if (c == maxc) {
            if (!maxid.empty()) {
                maxid += " ";
            }
            maxid += id;
        }
    }
    cout << "Столовые с максимальной стоимостью заказа: " << maxid << "\n";
    return 0;
}