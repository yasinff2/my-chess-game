#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const int size = 8;

void print_board(char board[size][size]) {
    cout << "   a  b  c  d  e  f  g  h" << '\n';
        for (int i = 0; i < size; i++) {
            cout << 8 - i << "  ";
            for (int j = 0; j < size; j++) {
                cout << board[i][j] << "  ";}
                cout << 8 - i << endl;}
         cout << "   a  b  c  d  e  f  g  h" << endl;}

void setup_board(char board[size][size]) {

    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            board[i][j]='.';

    for (int j = 0; j < size; j++)
        board[1][j]='p';

    for (int j = 0; j < size; j++)
        board[6][j]='P';


    board[0][0]=board[0][7] = 'r';
    board[0][1]=board[0][6] = 'n';
    board[0][2]=board[0][5] = 'b';
    board[0][3]='q';
    board[0][4]='k';

    board[7][0]=board[7][7] = 'R';
    board[7][1]=board[7][6] = 'N';
    board[7][2]=board[7][5] = 'B';
    board[7][3]='Q';
    board[7][4]='K';}

bool move_piece(char board[size][size], string move, bool whiteTurn) {
    if (move.size() != 5 || move[2] != ' ') 
    {   cout << "wrong format! like(e2 e4)" << endl;
        return false; }

    int fromCol = move[0] - 'a';
    int fromRow = 8 - (move[1] - '0');
    int toCol   = move[3] - 'a';
    int toRow   = 8 - (move[4] - '0');

    if (fromCol < 0 || fromCol >= 8 || toCol < 0 || toCol >= 8 ||
        fromRow < 0 || fromRow >= 8 || toRow < 0 || toRow >= 8) 
    {   cout << "out of range! try again :" << endl;
        return false; }

    char piece = board[fromRow][fromCol];

    if (piece == '.') 
    {   cout << "the origin house is empty." << endl;
        return false; }

    if (whiteTurn && !isupper(piece)) 
    {   cout << "It's White's turn!" << endl;
        return false; }
    if (!whiteTurn && !islower(piece)) 
    {   cout << "It's Black's turn!" << endl;
        return false; }

    if (piece == 'P') 
    {    if (fromCol == toCol && board[toRow][toCol] == '.') 
            {   if (fromRow - toRow == 1) 
                    {   board[toRow][toCol] = piece;
                        board[fromRow][fromCol] = '.';
                        if (toRow == 0 )
                            board[toRow][toCol] = 'Q';
                        return true; }
                if (fromRow == 6 && fromRow - toRow == 2 && board[fromRow - 1][fromCol] == '.') 
                    {   board[toRow][toCol] = piece;
                        board[fromRow][fromCol] = '.';
                        return true; }
            }
        if (abs(fromCol - toCol)== 1 && fromRow - toRow == 1 && islower(board[toRow][toCol]))
                    {   board[toRow][toCol] = piece;
                        board[fromRow][fromCol] = '.'; 
                        return true; 
                    }
        cout << "❌ illegal pawn move for White.\n";
        return false;
    }

    if (piece == 'p') 
        {   if (fromCol == toCol && board[toRow][toCol] == '.') 
               {   if (toRow - fromRow == 1) 
                       {    board[toRow][toCol] = piece;
                            board[fromRow][fromCol] = '.';
                            if (toRow == 7)
                                board[toRow][toCol] = 'q';
                            return true; }

                    if (fromRow == 1 && toRow - fromRow == 2 && board[fromRow + 1][fromCol] == '.') 
                        {   board[toRow][toCol] = piece;
                            board[fromRow][fromCol] = '.';
                            return true; }
                 }
            if (abs(fromCol - toCol)== 1 && toRow - fromRow == 1 && isupper(board[toRow][toCol]))
                    {   board[toRow][toCol] = piece;
                        board[fromRow][fromCol] = '.'; 
                        return true; 
                    }
            cout << "❌ illegal pawn move for Black.\n";
            return false;
        }

    if (piece == 'R' || piece == 'r')
        {
            if (fromRow != toRow && fromCol != toCol)
                { 
                    cout<< "❌ illegal rook move.\n";
                    return false; 
                }
        
        if (fromRow == toRow)
            {
                int step = (toCol > fromCol) ? 1:-1;
                 for (int c=fromCol + step; c != toCol; c+= step)
                    {   if (board[fromRow][c] != '.')
                            {
                                cout<<"❌ rook path blocked.\n";
                                return false;
                            }
                    }
           }else
                {
                    int step = (toRow > fromRow) ? 1 : -1;
                    for (int r = fromRow + step; r != toRow; r +=step )
                        {
                            if(board[r][fromCol] != '.')
                                {
                                    cout<<"❌ rook path blocked.\n";
                                    return false;
                                }
                        }
                }
            if ((isupper(piece) && isupper(board[toRow][toCol])) || (islower(piece) && islower(board[toRow][toCol]) ))
                {
                    cout<<"❌ can't capture your own piece.\n";
                    return false;
                }
        board[toRow][toCol] = piece;
        board[fromRow][fromCol] = '.';
        return true;
        }

        if (piece == 'N' || piece == 'n')
            {
                int dRow = abs(toRow - fromRow);
                int dCol = abs(toCol - fromCol);

                if (!((dRow == 2 && dCol == 1) || (dRow == 1 && dCol == 2 )))
                    {
                        cout<<"❌ illegal knight move.\n";
                        return false;
                    }
            
        
        if ((isupper(piece) && isupper(board[toRow][toCol])) || (islower(piece) && islower(board[toRow][toCol])))
            {
                cout<<"❌ can't capture your own piece.\n";
                return false;
            }

            board[toRow][toCol] = piece;
            board[fromRow][fromCol] = '.';
            return true;
            }

        if (piece == 'B' || piece == 'b')
            {
                int dRow = abs(toRow - fromRow);
                int dCol = abs(toCol - fromCol);

                if (dRow != dCol)
                    {
                        cout<<"❌ illegal bishop move.\n";
                        return false;
                    }

                int rowStep = (toRow > fromRow) ? 1 : -1;
                int colStep = (toCol > fromCol) ? 1 : -1;
                int r = fromRow + rowStep;
                int c = fromCol + colStep;

            while (r != toRow && c != toCol)
                {
                    if (board[r][c] != '.')
                        {
                            cout<<"❌ bishop path blocked.\n";
                            return false;
                        }
                    r +=rowStep;
                    c +=colStep;
                }
            
                if((isupper(piece) && isupper(board[toRow][toCol]) || islower(piece) && islower(board[toRow][toCol])))
                    {
                        cout<<"❌ can't capture your own piece.\n";
                        return false;
                    }

                board[toRow][toCol] = piece;
                board[fromRow][fromCol] =  '.';
                return true;


            }
    board[toRow][toCol] = piece;
    board[fromRow][fromCol] = '.';
    return true;
}


int main() {
    char board[size][size];
    setup_board(board);

    bool whiteTurn = true;

    while(true){
        print_board(board);
            cout<<"enter your move : (e2 e4 or Exit)";
                string move;
                    getline(cin,move);
        if(move== "exit"||move =="Exit")
            break;

        if(move_piece(board,move,whiteTurn)){
            whiteTurn = !whiteTurn;
        }
            else {
                cout<<"try again. "<<endl;}
    }
    print_board(board);

    system("pause"); 
    return 0;
}
