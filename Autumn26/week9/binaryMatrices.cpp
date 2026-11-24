#include <vector>
#include <iostream>

void next_binary(std::vector<int>& number) {
    int carry = 0;
    number[number.size() -1] += 1;
    for (int i = number.size() - 1; i >= 0; i--)
    {   
        number[i] = number[i] + carry;
        carry = 0;
        if(number[i]/2 == 1) {
            number[i] = number[i] - 2;
            carry = 1;
        }
    }
    
}

bool rows_in_order(const std::vector<std::vector<int>>& matrix, int& firstWrongRow) {
    for (int i = 0; i < matrix.size()-1; i++)
    {
        std::vector<int> nextRow = matrix[i+1], row = matrix[i], all1 = {1,1,1,1}, all0 = {0,0,0,0}; //All 1 and all 0 are for comparison

        if(row == all1 && nextRow == all0) {
            firstWrongRow = i+1;
            return false;
        }
        next_binary(row);
        if(nextRow != row) {
            firstWrongRow = i+1;
            return false;
        }
    }
    return true;
}

int largest_gap(const std::vector<std::vector<int>>& matrix) {
    int maxgap = 0, gap;
    for (int i = 0; i < matrix.size()-1; i++)
    {
        gap = 0;
        std::vector<int> nextRow = matrix[i+1], row = matrix[i]; //All 1 and all 0 are for comparison
        next_binary(row);
        while(nextRow != row) {
            next_binary(row);
            gap++;
        }
        if(maxgap < gap) {
            maxgap = gap;
        }
    }
    return maxgap;
}

int main() {
    std::vector<std::vector<std::vector<int>>> matrixes = {
        /*{
        {0, 1, 0, 1, 0},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0},
        {0, 1, 1, 0, 1},
        {0, 1, 1, 1, 0},
        {0, 1, 1, 1, 1},
        {1, 0, 0, 0, 1},
        {1, 0, 0, 0, 0},
        {1, 0, 0, 1, 0}
        },*/
        {
        {0,0,0,0},
        {0,0,0,1},
        {0,0,1,0}
        },
        /*{
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,1},
        {0,0,1,0}
        },*/
        {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {0, 1, 1, 0, 0}
        },
        {
        {0,0,0,0,0},
        {1,0,0,0,0},
        {1,0,0,0,1},
        {1,0,1,0,0}
        },
        {
        {1,0,0,0}
        }
    };
    for (int i = 0; i < matrixes.size(); i++)
    {
        std::vector<std::vector<int>> matrix = matrixes[i];
        int row = -1;

        /*if (rows_in_order(matrix, row)) {
            std::cout << "Rows are in order" << std::endl;
        } else {
            std::cout << "Rows are not in order" << std::endl;
            std::cout << "First incorrect row: " << row << std::endl;
        }*/
        int gap = largest_gap(matrix);
        std::cout << "Largest gap: " << gap << std::endl;
    }

    return 0;
}

/*int main() {
    std::vector<int> number = {0, 1, 1, 1};

    next_binary(number);

    for (int i = 0; i < number.size(); i++) {
        std::cout << number[i];
    }

    std::cout << std::endl;

    return 0;
}*/