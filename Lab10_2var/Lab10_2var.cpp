#include <iostream>
#include <string>
using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    const int ord_count = 20;

    cout << "Введите строку цен : ";
    string raw, prices;
    if (!getline(cin, raw)) return 0;
    for (char c : raw) if (c > 32) prices += c;

    cout << "Введите заказы от столовых (" << ord_count << " строк):\n";
    string best;
    int mcost = -1;

    for (int i = 0; i < ord_count && getline(cin, raw); ++i) {
        string line;
        for (char c : raw) if (c > 32) line += c;

        size_t p_end = line.find(')');
        if (p_end == string::npos || p_end == 0) continue;

        string id = line.substr(0, p_end);
        int cost = 0;

        for (size_t pos = p_end + 1; pos < line.size(); ) {
            size_t comma = line.find(',', pos);
            if (comma == string::npos) comma = line.size();

            size_t colon = line.find(':', pos);
            if (colon != string::npos && colon < comma && colon > pos) {
                string name = line.substr(pos, colon - pos);
                int kg = stoi(line.substr(colon + 1, comma - colon - 1));

                size_t k = prices.find(name + ":");
                if (k != string::npos) {
                    size_t v = k + name.size() + 1;
                    cost += kg * stoi(prices.substr(v, prices.find(',', v) - v));
                }
            }
            pos = comma + 1;
        }

        if (cost > mcost) mcost = cost, best = id;
        else if (cost == mcost) best += (best.empty() ? "" : " ") + id;
    }

    cout << "Столовые с максимальной стоимостью заказа: " << best << "\n";
    return 0;
}