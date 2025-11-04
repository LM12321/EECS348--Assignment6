/*
Name of Program: EECS 348 Assignment6
Author: Logan Whitt
KUID: 3152587

Description: asks for a file path to sudoku puzzle and returns the solution(s).
Inputs: file path name
Outputs: solution(s), how many solutions

Collaborators: ChatGPT for bugfixing and efficiancy improvments
stackoverflow for splitting a string and other bugfixes (mainly google's tho)
Other Sources: //https://stackoverflow.com/questions/14265581/parse-split-a-string-in-c-using-string-delimiter-standard-c

Creation Date: 11/03/25 - 11/03/25
*/


#include <iostream> //allows for inputs and outputs to terminal
#include <fstream>  //allows files to be read
#include <string>   //includes strings
#include <vector>   //includes vectors


using namespace std;    //for sanity

struct Sudoku{
    vector<vector<string>> board = {{}}; //board for presenting

    vector<int> row_bitboard = {0, 0, 0, 0, 0, 0, 0, 0, 0};    //initalize row bitboard
    vector<int> column_bitboard = {0, 0, 0, 0, 0, 0, 0, 0, 0};  //initalize column bitboard
    vector<int> grid_bitboard = {0, 0, 0, 0, 0, 0, 0, 0, 0};  //initalize grid bitboard

    /*
    each array is a different number
    index 0 is for 1's at each row/column
    100101100 means that:
        -there's a 1 at row/column 1
        -there's a 1 at row/column 4
        -there's a 1 at rows/columns 6 and 7
        -there's NOT a 1 at all other row's and columns
    */

};
typedef struct Sudoku Sudoku;

//Forward Declarations

void initalize_sudoku_bitboards(Sudoku& sudoku, const vector<string>& row_of_strings, const int& row_index);
void print_out_board(Sudoku& sudoku);
void print_out_bitboard(string& number, int bitboard);

Sudoku read_file_and_initalize_sudoku_board(std::string& filepath);
vector<string> convert_string_to_vector_of_strings_with_split(string line, const string& delimiter);

bool is_add_number_valid(Sudoku& sudoku, int number, int row_index, int column_index);
bool is_grid_add_valid(vector<int>& grid_bitboard, int number, int row_index, int column_index);
bool is_column_add_valid(vector<int>& column_bitboard, int number, int column_index);
bool is_row_add_valid(vector<int>& row_bitboard, int number, int row_index);

void add_item(Sudoku& sudoku, int number, int row_index, int column_index);
void remove_item(Sudoku& sudoku, int number, int row_index, int column_index);

Sudoku& _rec_solve(Sudoku& sudoku, int row_index, int column_index);
void solve_puzzle(Sudoku& sudoku);
int main();

int number_of_solutions = 0; //initalize the number of solutions


void initalize_sudoku_bitboards(Sudoku& sudoku, const vector<string>& row_of_strings, const int& row_index){
    //take in a row_of_strings from the sudoku file and initalize the items at a given row and all columns of the sudoku board

    int column_counter_index = 0;   //intialize column counter index
    int grid_index = 0; //initalize grid counter index

    if (row_index < 0 || row_index > 8){    //if the given index was invalid (0-8 are valid indexes)
        cout << "Invalid index at initalize bitboard row function" << endl; //let me know
        std::exit(EXIT_FAILURE);    //end program
    }

    if (row_of_strings.size() != 9){
        cout << "Invalid row given at initalize bitboard row function" << endl; //let the programmer know 
        std::exit(EXIT_FAILURE);    //end program
    }

    vector<string> valid_elements = {
        "1", "2", "3", "4", "5", "6", "7", "8", "9", "_"
    };  //initalize valid_elements

    for (string element: row_of_strings){   //iterate through row of strings
        
        for (string valid_element: valid_elements){    //ensure that all characters are valid
            if (element == valid_element){     //a valid element was found
                break;  //break out and continue iteration
            }
            
            if(valid_element == "_"){  //if we are at the end of valid elements ("_" is the last valid element)
                std::cout << "Invalid row given - invalid character was recieved:" << endl;      //let the user know there's an error
                std::cout << element << endl;    //print the element in question
                std::exit(EXIT_FAILURE);    //end program
            }
        }

        if (element != "_"){    //if not a gap
            int number_bitboard_index = stoi(element) - 1;  //get the bitboard number index so that way we can access the bitboard

            grid_index = 3 * (row_index/3) + column_counter_index / 3;    //get the grid index 

            /*
            3 * (row_index/3) as that gives us it's height number 
            column_counter_index / 3 as that gives us its horizontal placement
            */
            

            int row_mask = 1 << row_index;   //set the row mask at that index
            int column_mask = 1 << column_counter_index;    //get the mask at that column index
            int grid_mask = 1 << grid_index;    //get the mask at that grid index

            int current_row_bitboard = sudoku.row_bitboard[number_bitboard_index];  //get the current row_bitboard position
            int current_column_bitboard = sudoku.column_bitboard[number_bitboard_index]; //get the current column_bitboard position
            int current_grid_bitboard = sudoku.grid_bitboard[number_bitboard_index]; // get the current grid_bitboard_position
        

            if (row_mask & current_row_bitboard){  //if there is a row element already at that row
                //don't have to include and == as it will be 0 if false already
                std::cout << "Invalid file given - Two of the same elements in the same row" << endl;      //let the user know there's an error
                cout << "Row: " << row_index << endl;   //print out row header
                print_out_bitboard(element, current_row_bitboard);  //print out the row bitboard
                cout << row_index << endl;  //print out the row index
                std::exit(EXIT_FAILURE);    //end program

            }else if (column_mask & current_column_bitboard){  //if there is a column element already at that column
                std::cout << "Invalid file given - Two of the same elements in the same column" << endl;      //let the user know there's an error
                cout << "Column: " << column_counter_index << endl; //print out column header
                print_out_bitboard(element, current_column_bitboard);   //print out the column bitboard
                cout << column_counter_index << endl;  //print out the column index
                std::exit(EXIT_FAILURE);    //end program

            }else if (grid_mask & current_grid_bitboard){  //if there is a grid element already at that grid
                std::cout << "Invalid file given - Two of the same elements in the same grid" << endl;      //let the user know there's an error
                cout << "Grid: " << grid_index << endl; //print out grid header
                print_out_bitboard(element, current_grid_bitboard); //print out the grid bitboard
                cout << grid_index << endl;  //print out the grid index
                std::exit(EXIT_FAILURE);    //end program

            }
        

            sudoku.row_bitboard[number_bitboard_index] = current_row_bitboard | row_mask; //set that there is an element at that row
            sudoku.column_bitboard[number_bitboard_index] = current_column_bitboard | column_mask; //set that there is an element at that column
            sudoku.grid_bitboard[number_bitboard_index] =  current_grid_bitboard | grid_mask; //set that there is an element at that grid
        }

        column_counter_index++; //increment the column counter index
    }
}

void print_out_board(Sudoku& sudoku){
    //prints out sudoku board
    for (vector<string> row: sudoku.board){  //for each row in the board
        for(string element: row){   //for each element in the row
            cout << element << " "; //print the element out
        }
        cout << '\n';   //new line
    }
    cout << '\n';   //new line
}

void print_out_bitboard(string& number, int bitboard){
    //prints out a bitoard
    //for error purposes
    cout << number << ": ";     //get the number of the bitboard
    for (int i = 0; i < 9; i++){    //iterate through the index
        if (bitboard & 1 << i){ //if that number is 1
            cout << "1 ";   //print out 1
        }else{  //it's 0
            cout << "0 ";   //print out 0
        }
    }
    cout << '\n';   //print new line
}

Sudoku read_file_and_initalize_sudoku_board(std::string& filepath){
    //take in a given filepath and initalize sudoku board
    std::string line;   //initalize line string
    std::ifstream myfile (filepath);    //initalize file from filepath
    if (!myfile){   //couldn't find file
        cout << "File does not exist." << endl; //let the user know
        std::exit(EXIT_FAILURE);    //end program
    }
    
    Sudoku sudoku;  //intialize sudoku
    sudoku.board.resize(9); //make sure there are 9 elements in the board 2D matrix

    int row_counter_index = 0;    //initalize row counter index

    if (myfile.is_open()){  //if the file is open
        while ( getline (myfile, line)){  //while there are still lines to read
            if (line.empty()){  //empty line 
                continue;   //ignore and continue iteration
            }else if (line == "\r"){    //ignore Windows (as God intended)
                continue;   //ignore and continue iteration
            }

            vector<string> row_of_strings = convert_string_to_vector_of_strings_with_split(line, " ");  //split row of strings by space
            sudoku.board[row_counter_index] = row_of_strings ; //add row to rows on the Sudoku board

            if (row_of_strings.size() != 9){    //if the size of the row is not 9
                std::cout << "Invalid row given - invalid length of row:" << endl;      //let the user know there's an error
                std::cout << line << endl;    //print the row in question
                cout << row_of_strings.size() << endl;  // print out the size of the row that we failed to hit
                std::exit(EXIT_FAILURE);    //end program
            }
            
            initalize_sudoku_bitboards(sudoku, row_of_strings, row_counter_index); //initalize sudoku board for both column and row at given row index   

            row_counter_index++;    //increment the row counter
        }
    }

    myfile.close(); //close the file

    if (row_counter_index != 9){    //if there have not been 9 iterations (0 is 1... so ...8 is 9)

        std::cout << "Invalid file given - invalid length of board:" << endl;      //let the user know there's an error
        std::cout << row_counter_index << endl;    //print the row in question
        std::exit(EXIT_FAILURE);    //end program
    }

    return sudoku;  //return the board
}

vector<string> convert_string_to_vector_of_strings_with_split(string line, const string& delimiter){
    //splits a string and returns a vector of strings with a given delimiter
    //from https://stackoverflow.com/questions/14265581/parse-split-a-string-in-c-using-string-delimiter-standard-c
    
    vector<string> tokens; //initalize vector of tokens
    size_t position = 0; //initalize position
    string token;  //initalize token string

    while ((position = line.find(delimiter)) != string::npos) { //while there are still things to split
        token = line.substr(0, position);   //get token 
        tokens.push_back(token);    //push back 
        line.erase(0, position + delimiter.length());   //erase part that was split
        
    }
    if (!(line.empty()) && !(line[0] == '\r')){ //if the line isn't empty or the Windows hell symbol
        tokens.push_back(line); //add think to tokens
    }
    return tokens;  //return the vector of tokens
}

bool is_add_number_valid(Sudoku& sudoku, int number, int row_index, int column_index){
    //returns if you can add a number at the current row and index location

    vector<int>& row_bitboard = sudoku.row_bitboard;   //get row bitboard
    vector<int>& column_bitboard = sudoku.column_bitboard;   //get column bitboard
    vector<int>& grid_bitboard = sudoku.grid_bitboard; //get grid bitboard

    if (is_row_add_valid(row_bitboard, number, row_index) == false){ //is adding to the row valid
        return false;
    }
    if (is_column_add_valid(column_bitboard, number, column_index) == false){    //is adding to the column valid
        return false;
    }
    if (is_grid_add_valid(grid_bitboard, number, row_index, column_index) == false){  //is adding to the grid valid
        return false;
    }
    
    return true;    //all 3 passed, it's a valid add
}

bool is_grid_add_valid(vector<int>& grid_bitboard, int number, int row_index, int column_index){
    //returns if there isn't a number already in a grid index (found from a given row and column index)

    int number_bitboard_index = number - 1; //get the number bitboard index
    int grid_index = (row_index/3)* 3 + (column_index/3);   //get the grid index

    int mask = 1 << grid_index; //get the mask at the grid index
    int current_grid_bitboard_at_number = grid_bitboard[number_bitboard_index]; // get the 

    if (current_grid_bitboard_at_number & mask){
        return false; //invalid add
    }else{
        return true; //valid add
    }

}

bool is_column_add_valid(vector<int>& column_bitboard, int number, int column_index){
    //returns if there isn't a number already at a column index

    int number_bitboard_index = number - 1; //get the number bitboard index

    int current_column_bitboard_at_number = column_bitboard[number_bitboard_index];   //get the row bitboard of that number
    int mask = 1 << column_index;  //get the mask at the column index

    if (current_column_bitboard_at_number & mask){ //if there's a number already at that column
        return false;   //it's invalid, return false
    }
    else{   //it's valid
        return true;   //return true
    }
}

bool is_row_add_valid(vector<int>& row_bitboard, int number, int row_index){
    //returns if there isn't a number already at a row index

    int number_bitboard_index = number - 1; //get the number bitboard index

    int current_row_bitboard_at_number = row_bitboard[number_bitboard_index];   //get the row bitboard of that number
    int mask = 1 << row_index;  //get the mask at the row_index

    if (current_row_bitboard_at_number & mask){ //if there's a number already at that row
        return false;   //it's invalid, return false
    }
    else{   //it's valid
        return true;   //return true
    }
}

void add_item(Sudoku& sudoku, int number, int row_index, int column_index){
    //adds and item to the sudoku board
    int number_bitboard_index = number - 1; //get the number bitboard index
    int grid_index = (row_index/3)* 3 + (column_index/3);   //get the grid index

    int row_mask = 1 << row_index; // get the row mask at the row index
    int column_mask = 1 << column_index; //get the mask at the column index
    int grid_mask = 1 << grid_index; //get the grid mask at the grid index

    int current_row_bitboard = sudoku.row_bitboard[number_bitboard_index];  //get the current row_bitboard position
    int current_column_bitboard = sudoku.column_bitboard[number_bitboard_index]; //get the current column_bitboard position
    int current_grid_bitboard = sudoku.grid_bitboard[number_bitboard_index]; // get the current grid_bitboard_position

    sudoku.row_bitboard[number_bitboard_index] = current_row_bitboard | row_mask; //add the number to the row bitboard
    sudoku.column_bitboard[number_bitboard_index] = current_column_bitboard | column_mask; //add the number to the column bitboard
    sudoku.grid_bitboard[number_bitboard_index] =  current_grid_bitboard | grid_mask; //add the number to the grid bitboard

    sudoku.board[row_index][column_index] = to_string(number);   //add the string of the number to the board
        

}

void remove_item(Sudoku& sudoku, int number, int row_index, int column_index){
    //removes and item from the sudoku board
    int number_bitboard_index = number - 1; //get the number bitboard index
    int grid_index = (row_index/3)* 3 + (column_index/3);   //get the grid index

    int row_mask = 1 << row_index; // get the row mask at the row index
    int column_mask = 1 << column_index; //get the mask at the column index
    int grid_mask = 1 << grid_index; //get the grid mask at the grid index

    int current_row_bitboard = sudoku.row_bitboard[number_bitboard_index];  //get the current row_bitboard position
    int current_column_bitboard = sudoku.column_bitboard[number_bitboard_index]; //get the current column_bitboard position
    int current_grid_bitboard = sudoku.grid_bitboard[number_bitboard_index]; // get the current grid_bitboard_position

    sudoku.row_bitboard[number_bitboard_index] = current_row_bitboard ^ row_mask; //xor the row bitboard with the row mask to get the previous bitboard
    sudoku.column_bitboard[number_bitboard_index] = current_column_bitboard ^ column_mask; //xor the row bitboard with the row mask to get the previous bitboard
    sudoku.grid_bitboard[number_bitboard_index] =  current_grid_bitboard ^ grid_mask; //xor the row bitboard with the row mask to get the previous bitboard

    sudoku.board[row_index][column_index] = "_"; //set the symbol back to "_"
}

Sudoku& _rec_solve(Sudoku& sudoku, int row_index, int column_index){
    //recursively solves given sudoku board

    if (row_index == 8 && column_index == 8){   // we are at the end
        number_of_solutions++; //increment the global number of solutions by one
        cout << number_of_solutions << ": " << endl;    //print out the number of solutions
        print_out_board(sudoku);    //print out the board
        return sudoku;  //return the board
    }
    int next_row_index = row_index;  //initalize the next row index
    int next_column_index = column_index + 1;  //initalize the next column index to -1 as we need to check it really quick

    if (column_index == 8){ //if column index is at it's limit of 8
        next_column_index = 0;  //set the column index to 0 as we have wrapped around
        next_row_index = row_index + 1; //increment the row index by 1
    }//else do nothing as we have already initalized them

        if (sudoku.board[row_index][column_index] == "_"){ //if there's an empty spot
            for (int number = 1; number <= 9; number++){
                
                if(is_add_number_valid(sudoku, number, row_index, column_index) == true){   //if the number is a valid add
                    add_item(sudoku, number, row_index, column_index);  //add item to the board at the row and column index
                    
                    sudoku = _rec_solve(sudoku, next_row_index, next_column_index); //move over by 1 and continue the recursive solving

                    remove_item(sudoku, number, row_index, column_index);   //remove the item at that spot

                }
            }
        }else{  //not an empty space
            sudoku = sudoku = _rec_solve(sudoku, next_row_index, next_column_index); //move over by 1 and continue the recursive solving
        }
    
    return sudoku;  //dead end
}

void solve_puzzle(Sudoku& sudoku){
    //solves a given sudoku board

    int row_index = 0;
    int column_index = 0;
    Sudoku solve = _rec_solve(sudoku, row_index, column_index);
}

int main(){
    //solves a given sudoku board from user given file
    string user_string; //initalize file path string
    cout << "Please input file path: " << endl; //ask the user for filepath
    cin >> user_string; //get the file path
    cout << '\n';   //formatting reasons

    Sudoku sudoku = read_file_and_initalize_sudoku_board(user_string);    //get board
    cout << "Beginning board: " << endl;    //print out Beginning board
    print_out_board(sudoku);    //print out beginning of puzzle
    solve_puzzle(sudoku);   //solve the puzzle


    if (number_of_solutions == 0){
        cout << "There are no solutions. :( " << endl;
    }else if (number_of_solutions == 1){
        cout << "There is " << number_of_solutions << " solution." << endl;
    }else{
        cout << "There are " << number_of_solutions << " solutions." << endl;
    }

    return 0;
}
