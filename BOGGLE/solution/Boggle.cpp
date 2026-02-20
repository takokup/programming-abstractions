

#include <iostream>
#include "gboggle.h"
#include "grid.h"
#include "gwindow.h"
#include "gmath.h"
#include "lexicon.h"
#include "random.h"
#include "simpio.h"

using namespace std;

const int NUM_R = 4;
const int NUM_C = 4;

const int MIN_WORD_SIZE = 4;
const int BOGGLE_WINDOW_WIDTH = 650;
const int BOGGLE_WINDOW_HEIGHT = 350;

const string STANDARD_CUBES[16] = {
    "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
    "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
    "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
    "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};

const string BIG_BOGGLE_CUBES[25] = {
    "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
    "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCNSTW",
    "CEIILT", "CEILPT", "CEIPST", "DDLNOR", "DDHNOT",
    "DHHLOR", "DHLNOR", "EIIITT", "EMOTTT", "ENSSSU",
    "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};



void welcome();
void giveInstructions();



void fill(char lattersMatrix[NUM_R][NUM_C]);
Set<string> userT(Lexicon lex, Set<string>& userWords, char lattersMatrix[NUM_R][NUM_C]);
void computerT(Lexicon lex, Set<string>& userWords, int row, int col, string word, Grid<bool>& visited, char lattersMatrix[NUM_R][NUM_C]);
bool checkRules(string word, Lexicon lex, Grid<bool>& used, char lattersMatrix[NUM_R][NUM_C]);


bool checkNxt(string word, int index, int row, int col, Lexicon lex, Grid<bool>& used, char lattersMatrix[NUM_R][NUM_C]);
void switchElements(int i, int rand, Vector<string>& copy);
void highlightWord(string& word, Grid<bool>& used, bool highlight);




int main() {
    Lexicon lex("EnglishWords.dat");
    GWindow gw(BOGGLE_WINDOW_WIDTH, BOGGLE_WINDOW_HEIGHT);
    initGBoggle(gw);
    welcome();
    giveInstructions();

    char lattersMatrix[NUM_R][NUM_C];
    drawBoard(NUM_R, NUM_C);
    fill(lattersMatrix);
    Set<string> userWords;
    string word;
    Grid<bool> alreadyUsed(NUM_R, NUM_C);

    userWords = userT(lex, userWords, lattersMatrix);
     for (int i = 0; i < NUM_R; i++) {
         for (int j = 0; j < NUM_C; j++) {
             word = "";
             computerT(lex, userWords, i, j, word, alreadyUsed, lattersMatrix);
         }
     }

    return 0;
}


void welcome() {
    cout << "Welcome!  You're about to play an intense game ";
    cout << "of mind-numbing Boggle.  The good news is that ";
    cout << "you might improve your vocabulary a bit.  The ";
    cout << "bad news is that you're probably going to lose ";
    cout << "miserably to this little dictionary-toting hunk ";
    cout << "of silicon.  If only YOU had a gig of RAM..." << endl << endl;
}


void giveInstructions() {
    cout << endl;
    cout << "Do you want instructions ?";
    string answer = getLine();
    if (answer == "yes") {
    cout << "The boggle board is a grid onto which I ";
    cout << "I will randomly distribute cubes. These ";
    cout << "6-sided cubes have letters rather than ";
    cout << "numbers on the faces, creating a grid of ";
    cout << "letters on which you try to form words. ";
    cout << "You go first, entering all the words you can ";
    cout << "find that are formed by tracing adjoining ";
    cout << "letters. Two letters adjoin if they are next ";
    cout << "to each other horizontally, vertically, or ";
    cout << "diagonally. A letter can only be used once ";
    cout << "in each word. Words must be at least four ";
    cout << "letters long and can be counted only once. ";
    cout << "You score points based on word length: a ";
    cout << "4-letter word is worth 1 point, 5-letters ";
    cout << "earn 2 points, and so on. After your puny ";
    cout << "brain is exhausted, I, the supercomputer, ";
    cout << "will find all the remaining words and double ";
    cout << "or triple your paltry score." << endl << endl;
    cout << "Hit return when you're ready..." << endl;
     getLine();
    }
   
  
}

void switchElements(int i, int rand, Vector<string>& copy) {
    string temp = copy[i];
    copy[i] = copy[rand];
    copy[rand] = temp;
}
// this function writes letters in the Boggle board either randomly or based on user input.
void fill(char lattersMatrix[NUM_R][NUM_C]) {
    cout << "do you want to fill cubes yourself ? ";
    string user = getLine();
    if (user == "no") {
        Vector<string> copy;
        for (int i = 0; i < NUM_R * NUM_C; i++) {
            copy.add(STANDARD_CUBES[i]);
        }
        for (int i = 0; i < copy.size(); i++) {
            int rand = randomInteger(i, copy.size() - 1);
            switchElements(i, rand, copy);
        }

        for (int j = 0; j < NUM_C; j++) {
            for (int i = 0; i < NUM_R; i++) {
                char ch = copy[randomInteger(0, copy.size() - 1)][randomInteger(0, 5)];
                labelCube(i, j, ch);
                lattersMatrix[i][j] = ch;
            }
        }
    }
    else {
        int indx = 0;
        cout << "enter 16 character string :";
        string latters = getLine();
        latters = toUpperCase(latters);
        for (int j = 0; j < NUM_C; j++) {
            for (int i = 0; i < NUM_R; i++) {
                char ch = latters[indx];
                labelCube(i, j, ch);
                lattersMatrix[i][j] = ch;
                indx++;
            }
        }
    }
}
//function handles the user's turn by validating their input, 
//updating the list of words entered by the user 
// and highlighting valid words on the board.
Set<string> userT(Lexicon lex, Set<string>& userWords, char lattersMatrix[NUM_R][NUM_C]) {
    while (true) {
        Grid<bool> used(NUM_R, NUM_C);
        string word = getLine("enter found word : ");
        word = toUpperCase(word);
        if (word.empty()) break;
        if (checkRules(word, lex, used, lattersMatrix)) {
            bool highlight = true;
            highlightWord(word, used, highlight);
            cout << "You're Awesome!!" << endl;
            recordWordForPlayer(word, HUMAN);
            highlight = false;
            highlightWord(word, used, highlight);
            userWords.add(word);
        }
        else {
            cout << "You should think more..." << endl;
        }
    }
    return userWords;
}

bool checkRules(string word, Lexicon lex, Grid<bool>& used, char lattersMatrix[NUM_R][NUM_C]) {
    if (word.length() < 4 || !lex.contains(word)) return false;

    for (int i = 0; i < NUM_R; i++) {
        for (int j = 0; j < NUM_C; j++) {
            if (checkNxt(word, 0, i, j, lex, used, lattersMatrix)) {
                return true;
            }
        }
    }
    return false;
}
//whether a given word can be formed starting from a first position on the Boggle board,
//taking into account the rules , each letter must be used at most once.

bool checkNxt(string word, int ind, int row, int col, Lexicon lex, Grid<bool>& used, char lattersMatrix[NUM_R][NUM_C]) {
    if (ind == word.length()) return true;

    if (row < 0 || row >= NUM_R || col < 0 || col >= NUM_C || used[row][col]) return false;

    if (word[ind] != lattersMatrix[row][col]) return false;

    used[row][col] = true;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (checkNxt(word, ind + 1, row + i, col + j, lex, used, lattersMatrix)) {
                return true;
            }
        }
    }

    used[row][col] = false;
    return false;
}

void highlightWord(string& word, Grid<bool>& used, bool highlight) {
    for (int i = 0; i < NUM_R; i++) {
        for (int j = 0; j < NUM_C; j++) {
            if (used[i][j]) {
                highlightCube(i, j, highlight);
            }
        }
    }
    pause(500);
}
//computer chaecks every possibble words that can be made on the board,
//  it checks if it is english word.
//computer should not use user's words
void computerT(Lexicon lex, Set<string>& userWords, int row, int col, string word, Grid<bool>& alreadyUsed, char lattersMatrix[NUM_R][NUM_C]) {
    if (word.length() >= MIN_WORD_SIZE && lex.contains(word) && !userWords.contains(word)
        && !userWords.contains(toLowerCase(word)) && !userWords.contains(toUpperCase(word))) {
        recordWordForPlayer(word, COMPUTER);
        userWords.add(word);
    }

    if (word.length() >= MIN_WORD_SIZE && !lex.containsPrefix(word)) {
        return;
    }

    alreadyUsed[row][col] = true; 

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int upOrDown = row + i;
            int  leftOrRight = col + j;

            if (upOrDown >= 0 && upOrDown < NUM_R && leftOrRight >= 0 && leftOrRight < NUM_C && !alreadyUsed[upOrDown][leftOrRight]) {
                string newWord = word + lattersMatrix[upOrDown][leftOrRight];
                computerT(lex, userWords, upOrDown, leftOrRight, newWord, alreadyUsed, lattersMatrix);
            }
        }
    }

    alreadyUsed[row][col] = false; 
}