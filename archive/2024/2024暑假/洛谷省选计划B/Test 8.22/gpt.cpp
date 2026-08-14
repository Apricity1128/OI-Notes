#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#define int long long
using namespace std;

struct Flower {
    int color, position, beauty;
};

int maxBeauty(int n, vector<Flower>& redFlowers, vector<Flower>& blueFlowers) {
    auto calculateMaxDifference = [](const vector<int>& list1, const vector<int>& list2) {
        vector<int> sorted1 = list1;
        vector<int> sorted2 = list2;
        sort(sorted1.begin(), sorted1.end());
        sort(sorted2.begin(), sorted2.end());
        int total = 0;
        for (size_t i = 0; i < list1.size(); ++i) {
            total += abs(sorted1[i] - sorted2[i]);
        }
        return total;
    };

    auto prepareAndCalculateExpression = [&](auto expr) {
        vector<int> redValues, blueValues;
        for (const auto& r : redFlowers) {
            redValues.push_back(expr(r.position, r.beauty));
        }
        for (const auto& b : blueFlowers) {
            blueValues.push_back(expr(b.position, b.beauty));
        }
        return calculateMaxDifference(redValues, blueValues);
    };

    vector<int> exprResults;
    exprResults.push_back(prepareAndCalculateExpression([](int l, int w) { return l + w; }));
    exprResults.push_back(prepareAndCalculateExpression([](int l, int w) { return l - w; }));
    exprResults.push_back(prepareAndCalculateExpression([](int l, int w) { return -l + w; }));
    exprResults.push_back(prepareAndCalculateExpression([](int l, int w) { return -l - w; }));

    return *max_element(exprResults.begin(), exprResults.end());
}

signed main() {
	freopen("ex_flower2.in","r",stdin); 
    int n;
    cin >> n;
    
    vector<Flower> redFlowers, blueFlowers;
    
    for (int i = 0; i < 2 * n; ++i) {
        Flower flower;
        cin >> flower.color >> flower.position >> flower.beauty;
        if (flower.color == 0) {
            redFlowers.push_back(flower);
        } else {
            blueFlowers.push_back(flower);
        }
    }

    cout << maxBeauty(n, redFlowers, blueFlowers) << endl;
    
    return 0;
}

