#include <iostream>
#include <vector>
using namespace std;

int main() {
    int amount;

    // ask user for input
    cout << "Enter amount in cents: ";
    cin >> amount;

    // handle invalid input
    if (amount < 0) {
        cout << "Amount must be non-negative." << endl;
        return 1;
    }

    // vector to store number of ways
    vector<int> ways(amount + 1, 0);

    // base case
    ways[0] = 1;

    // coin values
    vector<int> coins = {1, 5, 10, 25};

    // compute combinations
    for (int coin : coins) {
        for (int j = coin; j <= amount; j++) {
            ways[j] += ways[j - coin];
        }
    }

    // output result
    cout << "Total number of ways to make " 
         << amount << " cents: " 
         << ways[amount] << endl;

    return 0;
}