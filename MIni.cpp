#include <iostream>
#include <vector>
using namespace std;

// Structure
struct PriceDemand {
    double price;
    double demand;
};

// Estimate Demand using Binary Search + Linear Interpolation
double estimateDemand(vector<PriceDemand> &curve, double price) {
    int n = curve.size();

    if (price <= curve[0].price)
        return curve[0].demand;
    if (price >= curve[n - 1].price)
        return curve[n - 1].demand;

    int lo = 0, hi = n - 1;

    while (hi - lo > 1) {
        int mid = (lo + hi) / 2;

        if (curve[mid].price <= price)
            lo = mid;
        else
            hi = mid;
    }

    double p1 = curve[lo].price;
    double p2 = curve[hi].price;
    double d1 = curve[lo].demand;
    double d2 = curve[hi].demand;

    double t = (price - p1) / (p2 - p1);

    return d1 + t * (d2 - d1);
}

// Revenue
double calculateRevenue(double price, double demand) {
    return price * demand;
}

// Find Optimal Price (Ternary Search)
double findOptimalPrice(vector<PriceDemand> &curve,
                        double &optDemand, double &optRevenue) {

    double lo = curve[0].price;
    double hi = curve[curve.size() - 1].price;

    for (int i = 0; i < 200; i++) {
        double m1 = lo + (hi - lo) / 3;
        double m2 = hi - (hi - lo) / 3;

        double r1 = calculateRevenue(m1, estimateDemand(curve, m1));
        double r2 = calculateRevenue(m2, estimateDemand(curve, m2));

        if (r1 < r2)
            lo = m1;
        else
            hi = m2;
    }

    double optimalPrice = (lo + hi) / 2;

    optDemand = estimateDemand(curve, optimalPrice);
    optRevenue = calculateRevenue(optimalPrice, optDemand);

    return optimalPrice;
}

// Print Table
void printCurve(vector<PriceDemand> &curve) {
    cout << "\nPrice\tDemand\tRevenue\n";

    for (int i = 0; i < curve.size(); i++) {
        double rev = calculateRevenue(curve[i].price, curve[i].demand);

        cout << curve[i].price << "\t"
             << curve[i].demand << "\t"
             << rev << endl;
    }
}

// Main
int main() {
    int n;
    cout << "Enter number of data points: ";
    cin >> n;

    vector<PriceDemand> curve(n);

    cout << "Enter price and demand:\n";

    for (int i = 0; i < n; i++) {
        cin >> curve[i].price >> curve[i].demand;

        if (i > 0 && curve[i].price <= curve[i - 1].price) {
            cout << "Enter increasing prices only!\n";
            i--;
        }
    }

    printCurve(curve);

    double optDemand, optRevenue;
    double optPrice = findOptimalPrice(curve, optDemand, optRevenue);

    cout << "\nOptimal Price: " << optPrice << endl;
    cout << "Expected Demand: " << optDemand << endl;
    cout << "Max Revenue: " << optRevenue << endl;

    return 0;
}