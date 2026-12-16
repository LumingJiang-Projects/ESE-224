#include <iostream>
#include <cfloat>

using namespace std;

class FloatArray {
private:
    static const int MaxValues = 100;
    float values[MaxValues];
    int NrValues;

    // Displays values in direct order
    void displayDirectHelper(int index) {
        if (index >= NrValues) return; // Base case: if index is out of bounds, return
        cout << values[index]; // Print the current value
        if (index < NrValues - 1) cout << " "; // Print a space if it's not the last value
        displayDirectHelper(index + 1); // Recursive call to display the next value
    }

    //Displays values in inverse order
    void displayInverseHelper(int index) { // Base case: if index is negative, return
        if (index < 0) return; // Print the current value
        cout << values[index]; // Print a space if it's not the first value
        if (index > 0) cout << " "; // Recursive call to display the previous value
        displayInverseHelper(index - 1); // Recursive call to display the previous value
    }

    // Finds minimum value
    float findMinHelper(int index, float currentMin) {
        if (index >= NrValues) return currentMin; // Base case: if index is out of bounds, return the current minimum
        if (values[index] < currentMin) // Update current minimum if the current value is smaller
            currentMin = values[index]; // Recursive call to check the next value
        return findMinHelper(index + 1, currentMin); // Recursive call to check the next value
    }

    // Finds maximum value
    float findMaxHelper(int index, float currentMax) { // Base case: if index is out of bounds, return the current maximum
        if (index >= NrValues) return currentMax; // Update current maximum if the current value is larger
        if (values[index] > currentMax) // Recursive call to check the next value
            currentMax = values[index]; // Recursive call to check the next value
        return findMaxHelper(index + 1, currentMax); // Recursive call to check the next value
    }

    // Sums up all the values in the array
    float sumHelper(int index) { // Base case: if index is out of bounds, return 0
        if (index >= NrValues) return 0; // Recursive call to sum the next value and add it to the current value
        return values[index] + sumHelper(index + 1); // Recursive call to sum the next value and add it to the current value
    }

    // Checks if a value exists in the array
    bool existsHelper(float val, int index) {
        if (index >= NrValues) return false; // Base case: if index is out of bounds, return false
        if (values[index] == val) return true; // If the current value matches the value we're looking for, return true
        return existsHelper(val, index + 1); // Recursive call to check the next value
    }

    // Counts the number of positive values in the array
    int countPositivesHelper(int index) {
        if (index >= NrValues) return 0; // Base case: if index is out of bounds, return 0
        if (values[index] > 0) // If the current value is positive, count it and continue checking the next value
            return 1 + countPositivesHelper(index + 1); // Recursive call to check the next value
        return countPositivesHelper(index + 1); // Recursive call to check the next value
    }

public:
    FloatArray() { // Constructor initializes the number of values to 0
        NrValues = 0;
    }

    void addValue(float val) { // Adds a value to the array if there is space
        if (NrValues < MaxValues)
            values[NrValues++] = val;
    }

    void displayDirect() { // Calls the helper function to display values in direct order
        displayDirectHelper(0);
    }

    void displayInverse() { // Calls the helper function to display values in inverse order
        displayInverseHelper(NrValues - 1);
    }

    float findMin() {
        return findMinHelper(0, FLT_MAX); // Start with the maximum possible float value
    }

    float findMax() {
        return findMaxHelper(0, -FLT_MAX); // Start with the minimum possible float value
    }

    float sum() { 
        return sumHelper(0); // Calls the helper function to calculate the sum of all values
    }

    bool exists(float val) {
        return existsHelper(val, 0); // Calls the helper function to check if the value exists in the array
    }

    int countPositives() {
        return countPositivesHelper(0); // Calls the helper function to count the number of positive values in the array
    }
};

int main() {
    FloatArray arr;

    // Initial array
    arr.addValue(1);
    arr.addValue(-2.3);
    arr.addValue(3);

    // Prompt user for additional values
    int n;
    cout << "How many elements you want to add? ";
    cin >> n;

    // Read values from user and add to the array
    float value;
    for (int i = 0; i < n; i++) {
        cout << "Enter your elements! " << i + 1 << ": ";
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

    // Display all the results after adding values and performing checks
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

    return 0;
}
