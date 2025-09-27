#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

std::vector<std::vector<int>> lookup;

int compute_common_segment(std::string &input_one, std::string &input_two,
                           int idx_a, int idx_b, int &longest_found, int current_len) {
    if (idx_a == 0 || idx_b == 0) {
        return 0;
    }
    if (lookup[idx_a][idx_b] != -1) {
        return lookup[idx_a][idx_b];
    }
    if (input_one[idx_a - 1] == input_two[idx_b - 1]) {
        int child = compute_common_segment(input_one, input_two, idx_a - 1, idx_b - 1, longest_found, current_len + 1);
        lookup[idx_a][idx_b] = child + 1;
        longest_found = std::max(longest_found, lookup[idx_a][idx_b]);
        return lookup[idx_a][idx_b];
    } else {
        compute_common_segment(input_one, input_two, idx_a - 1, idx_b, longest_found, 0);
        compute_common_segment(input_one, input_two, idx_a, idx_b - 1, longest_found, 0);
        lookup[idx_a][idx_b] = 0;
        return 0;
    }
}

void show_lookup_matrix(const std::string &input_one, const std::string &input_two, int rows, int cols) {
    std::cout << "\nMemoization matrix (indices show contiguous matches):\n";
    std::cout << "    ";
    int j = 0;
    do {
        if (j == 0)
            std::cout << "   ";
        else
            std::cout << std::setw(3) << input_two[j - 1];
        ++j;
    } while (j <= cols);
    std::cout << "\n";
    int i = 0;
    do {
        if (i == 0)
            std::cout << "   ";
        else
            std::cout << " " << input_one[i - 1] << " ";
        int jj = 0;
        do {
            if (lookup[i][jj] == -1) {
                std::cout << std::setw(3) << "0";
            } else {
                std::cout << std::setw(3) << lookup[i][jj];
            }
            ++jj;
        } while (jj <= cols);
        std::cout << std::endl;
        ++i;
    } while (i <= rows);
}

std::string recover_segment(std::string &input_one, std::string &input_two, int longest_found) {
    int x = 0;
    do {
        int y = 0;
        do {
            if (lookup[x][y] == longest_found && longest_found > 0) {
                return input_one.substr(x - longest_found, longest_found);
            }
            ++y;
        } while (y <= static_cast<int>(input_two.length()));
        ++x;
    } while (x <= static_cast<int>(input_one.length()));
    return "";
}

int main() {
    std::string input_one, input_two;
    std::cout << "Type the opening string: ";
    std::cin >> input_one;
    std::cout << "Type the follow-up string: ";
    std::cin >> input_two;
    if (input_one.size() != input_two.size()) {
        std::cerr << "Mismatch in lengths: this tool expects both entries to be the same size.\n";
        return 1;
    }
    int len_one = static_cast<int>(input_one.size());
    int len_two = static_cast<int>(input_two.size());
    lookup.assign(len_one + 1, std::vector<int>(len_two + 1, -1));
    int longest_found = 0;
    compute_common_segment(input_one, input_two, len_one, len_two, longest_found, 0);
    show_lookup_matrix(input_one, input_two, len_one, len_two);
    std::string result = recover_segment(input_one, input_two, longest_found);
    std::cout << "\nLongest contiguous matching fragment: \"" << result << "\"";
    std::cout << "  (length = " << longest_found << ")\n";
    return 0;
}
