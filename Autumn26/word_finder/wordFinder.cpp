#include <vector>
#include <string>
#include <iostream>

//Returns by refrence character vector of the chosen row
void selectVectorRow(const std::vector<std::string>& grid,int rowNumber,  std::vector<char>& rowVector) {
    rowVector.clear();
    for (int i = 0; i < (grid[rowNumber]).size(); i++)
    {
        rowVector.push_back(grid[rowNumber][i]);
    }
}

//Returns by refrence character vector of the chosen column
void selectVectorColoumn(const std::vector<std::string>& grid,int columnNumber,  std::vector<char>& columnVector) {
    columnVector.clear();
    for (int i = 0; i < grid.size(); i++)
    {
        columnVector.push_back(grid[i][columnNumber]);
    }
}

//Given a character vector and the word this function finds if the word is in the vector and sends back by refrence it's location and if it has been found by return
void findWord(std::vector<char>& charVector, std::string word, std::vector<int>& locationVector, bool& found) {
    //This for loop checks for a valid occasion.

    for (int k = 0; k < charVector.size() && !found; k++)
    {   
        locationVector.clear();
        if(charVector[k] == word[0]) {
            //Looks to the right/down after checking there is enough space

            if(charVector.size() - k >= word.size()) {
                found = true;
                for (int j = 0; j < word.size(); j++)
                {
                    locationVector.push_back(k+j);
                    if(charVector[k+j] != word[j]) {
                        found = false;
                    }
                }
            }
            //Looks to the left/up after checking there is enough space
            //#This is outside the exact spec so it is commented out
            /*else if(k+1 >= word.size() ) {
                found = true;
                for (int j = 0; j < word.size(); j++)
                {
                    locationVector.push_back(k-j);
                    if(charVector[k-j] != word[j]) {
                        found = false;
                    }
                }  
            }*/
        }
    }
}

void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
    ) 
{
    //Checks for each word
    std::vector<char> rowVector, columnVector;
    std::vector<int> location;
    std::string word ,blankword; 
    bool found;
    //Sets up solution as blank (What would be outputted if no words existed in the grid)
    for (int k = 0; k < grid[0].size(); k++)
    {
        blankword.push_back('#');
    }
    for (int i = 0; i < grid.size(); i++)
    {
        solution.push_back(blankword);
    }
    //Goes through each word
    for (int i = 0; i < words.size(); i++)
    {
        word = words[i]; 
        //For each row when the word has not be found
        found = false;
        for (int row = 0; row < grid.size() && !found; row++)
        {
            //Gets the character vector for the row
            selectVectorRow(grid, row, rowVector);
            findWord(rowVector, word, location, found);
            //If found sets location in solution
            if(found) {
                for (int k = 0; k < location.size(); k++)
                {
                    solution[row][location[k]] = word[k];
                }
            }
        }

        //For each column when the word has not be found
        for (int column = 0; column < (grid[0]).size() && !found; column++)
        {
            //Gets the character vector for the column
            selectVectorColoumn(grid, column, columnVector);
            findWord(columnVector, word, location, found);
            //If found sets location in solution
            if(found) {
                for (int k = 0; k < location.size(); k++)
                {
                    solution[location[k]][column] = word[k];
                }
            }
        }   
        //If not found at all put in not found list
        //This works as when a word is found it exits the for loop before it can be changed to false
        if(!found) {
            not_found.push_back(word);
        }
    }

    
}

int main(){

    std::vector<std::vector<std::string>> grids = {{
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    },
    {
        "boonseg",
        "asveghe",
        "cshesve",
        "onhdgad",
        "nnevers",
        "singles"
    }
    };

    std::vector<std::vector<std::string>> wordsS = {
        {"peanut", "bot", "mango", "apple", "cinnamon"},
        {"boons", "bacon", "single", "never", "height", "beans"}
    };

    std::vector<std::vector<std::string>> expected_solutions = {
        {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
        },
        {
        "boons##",
        "a######",
        "c######",
        "o######",
        "nnever#",
        "single#"
        }
    };

    std::vector<std::vector<std::string>> expected_not_founds = {
        {"mango", "cinnamon"},
        {"height", "beans"}
    };

    std::vector<std::string> solution;
    std::vector<std::string> not_found;
    for (int i = 0; i < grids.size(); i++)
    {
        std::vector<std::string> grid = grids[i];
        std::vector<std::string> words = wordsS[i];
        solution.clear();
        not_found.clear();
        std::vector<std::string> expected_solution = expected_solutions[i];
        std::vector<std::string> expected_not_found = expected_not_founds[i];
        find_words(grid, words, solution, not_found); 
        if( (solution == expected_solution) && (not_found == expected_not_found) ){
            std::cout << "test passed" << std::endl;
        }
        else{
            std::cout << "test failed" << std::endl;
        }

        std::cout << "solution:" << std::endl;
        for(int i = 0; i < solution.size(); i++){
            std::cout << solution[i] << std::endl;
        }

        std::cout << "not found:" << std::endl;
        for(int i = 0; i < not_found.size(); i++){
            std::cout << not_found[i] << std::endl;
        }
    }

}