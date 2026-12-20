#include <iostream>
#include <vector>
using namespace std;

void permutations(vector<int>& a, int index) {
    if (index == a.size()) {
        for (int x : a) cout << x << " ";
        cout << endl;
        return;
    }

    for (int i = index; i < a.size(); i++) {
        swap(a[index], a[i]);
        permutations(a, index + 1);
        swap(a[index], a[i]);
    }
}

void combinations(vector<int>& a, vector<int>& result,
                  int start, int k) {
    if (result.size() == k) {
        for (int x : result) cout << x << " ";
        cout << endl;
        return;
    }

    for (int i = start; i < a.size(); i++) {
        result.push_back(a[i]);
        combinations(a, result, i + 1, k);
        result.pop_back();
    }
}

void subsets(vector<int>& a, vector<int>& result, int index) {
    if (index == a.size()) {
        cout << "{ ";
        for (int x : result) cout << x << " ";
        cout << "}" << endl;
        return;
    }

    result.push_back(a[index]);
    subsets(a, result, index + 1);

    result.pop_back();
    subsets(a, result, index + 1);
}

int main() {
    int n, choice, k;

    cout << "GENERATING COMBINATORIAL OBJECTS\n";
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> a(n);

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    cout << "\n1. Permutations";
    cout << "\n2. Combinations";
    cout << "\n3. Subsets";
    cout << "\nEnter your choice: ";
    cin >> choice;

    if (choice == 1) {
        cout << "\nPermutations:\n";
        permutations(a, 0);
    }
    else if (choice == 2) {
        cout << "Enter combination size (k): ";
        cin >> k;

        if (k < 0 || k > n) {
            cout << "Invalid combination size.\n";
            return 0;
        }

        vector<int> result;
        cout << "\nCombinations:\n";
        combinations(a, result, 0, k);
    }
    else if (choice == 3) {
        vector<int> result;
        cout << "\nSubsets:\n";
        subsets(a, result, 0);
    }
    else {
        cout << "Invalid choice.\n";
    }

    return 0;
}