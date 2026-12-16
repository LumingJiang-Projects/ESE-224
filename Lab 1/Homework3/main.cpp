#include <iostream>
#include <cfloat>

using namespace std;

class FloatArray {
private:
    static const int MaxValues = 100;
    float values[MaxValues];
    int NrValues;

    // Displays values in direct order
    void displayDirectHelper(int index) { // Base case: if index is out of bounds, return
        if (index >= NrValues) return; // Print the current value
        cout << values[index]; // Print a space if it's not the last value
        if (index < NrValues - 1) cout << " "; // Recursive call to display the next value
        displayDirectHelper(index + 1); // Recursive call to display the next value
    }

    void displayInverseHelper(int index) { // Base case: if index is negative, return
        if (index < 0) return; // Print the current value
        cout << values[index]; // Print a space if it's not the first value
        if (index > 0) cout << " "; // Recursive call to display the previous value
        displayInverseHelper(index - 1); // Recursive call to display the previous value
    }

    float findMinHelper(int index, float currentMin) { // Base case: if index is out of bounds, return the current minimum
        if (index >= NrValues) return currentMin; // Update current minimum if the current value is smaller
        if (values[index] < currentMin) currentMin = values[index]; // Recursive call to check the next value
        return findMinHelper(index + 1, currentMin); // Recursive call to check the next value
    }

    float findMaxHelper(int index, float currentMax) { // Base case: if index is out of bounds, return the current maximum
        if (index >= NrValues) return currentMax; // Update current maximum if the current value is larger
        if (values[index] > currentMax) currentMax = values[index]; // Recursive call to check the next value
        return findMaxHelper(index + 1, currentMax); // Recursive call to check the next value
    }

    float sumHelper(int index) { // Base case: if index is out of bounds, return 0
        if (index >= NrValues) return 0; // Recursive call to sum the next value and add it to the current value
        return values[index] + sumHelper(index + 1); // Recursive call to sum the next value and add it to the current value
    }

    bool existsHelper(float val, int index) { // Base case: if index is out of bounds, return false
        if (index >= NrValues) return false; // If the current value matches the value we're looking for, return true
        if (values[index] == val) return true; // Recursive call to check the next value
        return existsHelper(val, index + 1); // Recursive call to check the next value
    }

    int countPositivesHelper(int index) { // Base case: if index is out of bounds, return 0
        if (index >= NrValues) return 0; // If the current value is positive, count it and continue checking the next value
        if (values[index] > 0) return 1 + countPositivesHelper(index + 1); // Recursive call to check the next value
        return countPositivesHelper(index + 1); // Recursive call to check the next value
    }

    // Recursive helper to find the max in a given array and mark it
    float findMaxAndMark(float temp[], int size) { // Base case: if size is 0, return a very small number
        float maxVal = -FLT_MAX; // Initialize maxVal to the smallest possible float value
        int maxIndex = -1; // Loop through the array to find the maximum value and its index
        for (int i = 0; i < size; i++) { // Update maxVal and maxIndex if the current value is greater than maxVal
            if (temp[i] > maxVal) { // Update maxVal and maxIndex if the current value is greater than maxVal
                maxVal = temp[i];
                maxIndex = i;
            }
        }
        if (maxIndex != -1) temp[maxIndex] = -FLT_MAX; // Mark it as used
        return maxVal; // Return the maximum value found
    }

public:
    FloatArray() { // Constructor initializes the number of values to 0
        NrValues = 0;
    }

    // Adds a value to the array if there is space
    void addValue(float val) {
        if (NrValues < MaxValues)
            values[NrValues++] = val;
    }

    // Public methods to call the helper functions
    void displayDirect() { displayDirectHelper(0); }
    void displayInverse() { displayInverseHelper(NrValues - 1); }
    float findMin() { return findMinHelper(0, FLT_MAX); }
    float findMax() { return findMaxHelper(0, -FLT_MAX); }
    float sum() { return sumHelper(0); }
    bool exists(float val) { return existsHelper(val, 0); }
    int countPositives() { return countPositivesHelper(0); }

    // ----------------- Exercise 3 -----------------
    void findFiveLargest(float result[5]) {
        if (NrValues < 5) {
            cout << "Not enough values to find five largest." << endl;
            return;
        }

        float temp[MaxValues];
        for (int i = 0; i < NrValues; i++)
            temp[i] = values[i];

        // Recursively select the max 5 times
        for (int i = 0; i < 5; i++)
            result[i] = findMaxAndMark(temp, NrValues);
    }
};

int main() {
    FloatArray arr;

    // Initial array
    arr.addValue(1);
    arr.addValue(-2.3);
    arr.addValue(3);
    arr.addValue(4.92);
    arr.addValue(5);
    arr.addValue(4.5);
    arr.addValue(0.2);

    // Prompt user for additional values
    int n;
    cout << "How many elements you want to add? ";
    cin >> n;

    // Prompst user for additional values
    float value;
    for (int i = 0; i < n; i++) {
        cout << "Enter your element " << i + 1 << ": ";
        cin >> value;
        arr.addValue(value);
    }

    // Prompt user for existence checks
    int checks;
    cout << "How many existence checks? ";
    cin >> checks;

    // Read values to check from user
    float checkValues[100];
    for (int i = 0; i < checks; i++) {
        cout << "Enter value to check: ";
        cin >> checkValues[i];
    }

    // Display array results
    cout << "\ndirect order display: ";
    arr.displayDirect();

    cout << "\ninverse order display: ";
    arr.displayInverse();

    cout << "\nmaximum value: " << arr.findMax();
    cout << "\nminimum value: " << arr.findMin();
    cout << "\nsum: " << arr.sum();
    cout << "\npositive element count: " << arr.countPositives();

    cout << "\nexistence check:\n";
    for (int i = 0; i < checks; i++) {
        cout << checkValues[i] << " "
             << (arr.exists(checkValues[i]) ? "exists" : "does not exist")
             << endl;
    }

    // Exercise 3: five largest values
    if (arr.sum() != 0) { // Only attempt if there are values
        float fiveLargest[5];
        arr.findFiveLargest(fiveLargest);

        cout << "\nFive largest elements: ";
        for (int i = 0; i < 5; i++) {
            cout << fiveLargest[i];
            if (i < 4) cout << " ";
        }
        cout << endl;
    }

    return 0;
}


