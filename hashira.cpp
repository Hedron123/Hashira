#include <bits/stdc++.h>
using namespace std;

long long baseToDecimal(const string &num, int base) {
    long long result = 0;
    for (char c : num) {
        int digit;
        if (isdigit(c))
            digit = c - '0';
        else
            digit = tolower(c) - 'a' + 10;
        result = result * base + digit;
    }
    return result;
}

vector<double> gaussSolve(vector<vector<double>> A, vector<double> b) {
    int n = A.size();
    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int r = i + 1; r < n; r++) {
            if (abs(A[r][i]) > abs(A[pivot][i]))
                pivot = r;
        }
        swap(A[i], A[pivot]);
        swap(b[i], b[pivot]);
        for (int r = i + 1; r < n; r++) {
            double factor = A[r][i] / A[i][i];
            for (int c = i; c < n; c++)
                A[r][c] -= factor * A[i][c];
            b[r] -= factor * b[i];
        }
    }
    vector<double> x(n);
    for (int i = n - 1; i >= 0; i--) {
        double sum = b[i];
        for (int j = i + 1; j < n; j++)
            sum -= A[i][j] * x[j];
        x[i] = sum / A[i][i];
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    string jsonStr((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    auto findValue = [&](const string &key) {
        size_t pos = jsonStr.find(key);
        if (pos == string::npos) return string{};
        pos = jsonStr.find(":", pos);
        if (pos == string::npos) return string{};
        pos++;
        while (pos < jsonStr.size() && (jsonStr[pos] == ' ' || jsonStr[pos] == '\"'))
            pos++;
        size_t endPos = pos;
        while (endPos < jsonStr.size() && jsonStr[endPos] != ',' && jsonStr[endPos] != '\"' && jsonStr[endPos] != '}')
            endPos++;
        return jsonStr.substr(pos, endPos - pos);
    };
    int n = stoi(findValue("\"n\""));
    int k = stoi(findValue("\"k\""));
    struct Root {
        long long x;
        long long y;
    };
    vector<Root> roots;
    for (int i = 1; i <= n; i++) {
        string idx = "\"" + to_string(i) + "\"";
        size_t pos = jsonStr.find(idx);
        if (pos == string::npos) continue;
        size_t basePos = jsonStr.find("\"base\"", pos);
        if (basePos == string::npos) continue;
        size_t baseStart = jsonStr.find("\"", basePos + 6);
        baseStart++;
        size_t baseEnd = jsonStr.find("\"", baseStart);
        string baseStr = jsonStr.substr(baseStart, baseEnd - baseStart);
        int base = stoi(baseStr);
        size_t valPos = jsonStr.find("\"value\"", pos);
        if (valPos == string::npos) continue;
        size_t valStart = jsonStr.find("\"", valPos + 7);
        valStart++;
        size_t valEnd = jsonStr.find("\"", valStart);
        string valStr = jsonStr.substr(valStart, valEnd - valStart);
        long long x_val = i;
        long long y = baseToDecimal(valStr, base);
        roots.push_back({x_val, y});
    }
    if ((int)roots.size() < k) {
        cerr << "Not enough roots to solve polynomial\n";
        return 1;
    }
    vector<vector<double>> A(k, vector<double>(k));
    vector<double> b(k);
    for (int i = 0; i < k; i++) {
        long long x = roots[i].x;
        long long y = roots[i].y;
        double val = 1;
        for (int j = 0; j < k; j++) {
            A[i][j] = val;
            val *= x;
        }
        b[i] = y;
    }
    vector<double> coeffs;
    try {
        coeffs = gaussSolve(A, b);
    } catch (exception &e) {
        cerr << "Error solving linear equations: " << e.what() << "\n";
        return 1;
    }
    cout.precision(12);
    for (int i = 0; i < k; i++) {
        cout << coeffs[i] << (i == k - 1 ? '\n' : ' ');
    }
    return 0;
}