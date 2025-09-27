#include <iostream>
#include <vector>
#include <string>

using namespace std;

class SubstringInspector {
private:
    string alpha_str, beta_str;
    vector<vector<int>> matrix_map;
    string longest_shared;
    int common_max;

public:
    SubstringInspector(const string& a, const string& b)
        : alpha_str(a), beta_str(b), longest_shared(""), common_max(0)
    {
        int alpha_size = static_cast<int>(alpha_str.size());
        int beta_size = static_cast<int>(beta_str.size());
        matrix_map.assign(alpha_size + 1, vector<int>(beta_size + 1, 0));
    }

    void locateLongest() {
        int alpha_size = static_cast<int>(alpha_str.size());
        int beta_size = static_cast<int>(beta_str.size());
        int end_at = 0;

        for (int outer = 1; outer <= alpha_size; ++outer) {
            for (int inner = 1; inner <= beta_size; ++inner) {
                if (alpha_str[outer - 1] == beta_str[inner - 1]) {
                    matrix_map[outer][inner] = matrix_map[outer - 1][inner - 1] + 1;
                    if (matrix_map[outer][inner] > common_max) {
                        common_max = matrix_map[outer][inner];
                        end_at = outer;
                    }
                } else {
                    matrix_map[outer][inner] = 0;
                }
            }
        }

        if (common_max > 0) {
            longest_shared = alpha_str.substr(end_at - common_max, common_max);
        } else {
            longest_shared = "";
        }
    }

    void printMatrix() const {
        int alpha_size = static_cast<int>(alpha_str.size());
        int beta_size = static_cast<int>(beta_str.size());

        cout << "\nMatch grid:\n   ";
        for (int inner = 0; inner < beta_size; ++inner) {
            cout << beta_str[inner] << " ";
        }
        cout << "\n";

        for (int outer = 0; outer <= alpha_size; ++outer) {
            if (outer == 0) cout << "  ";
            else cout << alpha_str[outer - 1] << " ";
            for (int inner = 0; inner <= beta_size; ++inner) {
                cout << matrix_map[outer][inner] << " ";
            }
            cout << "\n";
        }
    }

    void report() const {
        cout << "\nShared segment: " << (longest_shared.empty() ? "<none>" : longest_shared) << "\n";
        cout << "Shared length : " << common_max << "\n";
    }
};

int main() {
    string alpha_str, beta_str;

    cout << "Enter sequence A: ";
    getline(cin, alpha_str);
    cout << "Enter sequence B: ";
    getline(cin, beta_str);

    SubstringInspector inspector(alpha_str, beta_str);
    inspector.locateLongest();
    inspector.printMatrix();
    inspector.report();

    return 0;
}
