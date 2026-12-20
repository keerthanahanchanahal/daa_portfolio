#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

const int INF = INT_MAX;

// Store the best solution
int bestCost;
vector<int> bestPath;
int nodesVisited;

// Branch-and-Bound
void branchAndBound(
    const vector<vector<int>>& cost,
    vector<bool>& visited,
    vector<int>& path,
    int currentCity,
    int count,
    int currentCost
) {
    nodesVisited++;

    int n = cost.size();

    // All cities visited: return to starting city
    if (count == n) {
        int totalCost = currentCost + cost[currentCity][0];

        if (totalCost < bestCost) {
            bestCost = totalCost;
            bestPath = path;
            bestPath.push_back(0);
        }
        return;
    }

    // Calculate a simple lower bound
    int lowerBound = currentCost;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            int minEdge = INF;

            for (int j = 0; j < n; j++) {
                if (i != j)
                    minEdge = min(minEdge, cost[i][j]);
            }

            lowerBound += minEdge;
        }
    }

    if (lowerBound >= bestCost)
        return;

    // Explore unvisited cities
    for (int nextCity = 1; nextCity < n; nextCity++) {
        if (!visited[nextCity]) {
            visited[nextCity] = true;
            path.push_back(nextCity);

            branchAndBound(
                cost,
                visited,
                path,
                nextCity,
                count + 1,
                currentCost + cost[currentCity][nextCity]
            );

            path.pop_back();
            visited[nextCity] = false;
        }
    }
}

// Brute Force
int bruteForce(
    const vector<vector<int>>& cost,
    vector<int>& bestBrutePath,
    long long& permutations
) {
    int n = cost.size();

    vector<int> cities;

    for (int i = 1; i < n; i++)
        cities.push_back(i);

    int minimumCost = INF;

    do {
        permutations++;

        int currentCost = 0;
        int previous = 0;

        for (int city : cities) {
            currentCost += cost[previous][city];
            previous = city;
        }

        currentCost += cost[previous][0];

        if (currentCost < minimumCost) {
            minimumCost = currentCost;
            bestBrutePath = {0};

            for (int city : cities)
                bestBrutePath.push_back(city);

            bestBrutePath.push_back(0);
        }

    } while (next_permutation(cities.begin(), cities.end()));

    return minimumCost;
}

// Display route
void displayPath(const vector<int>& path) {
    for (int city : path)
        cout << city << " ";

    cout << "\n";
}

int main() {
    int n;

    cout << "Enter number of cities: ";
    cin >> n;

    if (n < 2) {
        cout << "Enter at least 2 cities.\n";
        return 0;
    }

    vector<vector<int>> cost(n, vector<int>(n));

    cout << "Enter the cost matrix:\n";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
        }
    }

    // Branch-and-Bound
    bestCost = INF;
    nodesVisited = 0;

    vector<bool> visited(n, false);
    vector<int> path = {0};

    visited[0] = true;

    branchAndBound(cost, visited, path, 0, 1, 0);

    cout << "\nBranch-and-Bound:\n";
    cout << "Minimum tour cost: " << bestCost << "\n";
    cout << "Optimal route: ";
    displayPath(bestPath);
    cout << "Search nodes visited: " << nodesVisited << "\n";

    // Brute Force
    vector<int> brutePath;
    long long permutations = 0;

    int bruteCost = bruteForce(cost, brutePath, permutations);

    cout << "\nBrute Force:\n";
    cout << "Minimum tour cost: " << bruteCost << "\n";
    cout << "Optimal route: ";
    displayPath(brutePath);
    cout << "Tours examined: " << permutations << "\n";

    return 0;
}