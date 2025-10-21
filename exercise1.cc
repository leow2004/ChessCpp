 // C++ Guided Practical Exercise 1

#include <iostream>
#include <cstdlib>
using namespace std;

enum PieceType {PAWN,CASTLE,KNIGHT,BISHOP,QUEEN,KING};
enum PlayerColour {BLACK,WHITE};

struct Piece
{ PieceType type;
  PlayerColour colour;
};

Piece* board [8][8]; // [row,bottom=0][column,left=0]

void putPlayersPieces(PlayerColour colour)
{
    int majorRow, pawnRow;
    if (colour == WHITE) { majorRow = 0; pawnRow = 1; }
    else { majorRow = 7; pawnRow = 6; }

    // Place pawns
    for (int col = 0; col <= 7; ++col)
    {
        // if there's already something there (defensive), delete it
        if (board[pawnRow][col]) { delete board[pawnRow][col]; board[pawnRow][col] = nullptr; }

        Piece* p = new Piece;
        p->type = PAWN;
        p->colour = colour;
        board[pawnRow][col] = p;
    }

    // Place major pieces in order: CASTLE, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, CASTLE
    for (int col = 0; col <= 7; ++col)
    {
        if (board[majorRow][col]) { delete board[majorRow][col]; board[majorRow][col] = nullptr; }

        Piece* p = new Piece;
        p->colour = colour;
        switch (col)
        {
        case 0: case 7: p->type = CASTLE; break;
        case 1: case 6: p->type = KNIGHT; break;
        case 2: case 5: p->type = BISHOP; break;
        case 3:         p->type = QUEEN;  break;
        case 4:         p->type = KING;   break;
        default:        p->type = PAWN;   break; // should not happen
        }
        board[majorRow][col] = p;
    }
}


void displayBoard()
{ int row,column;
  cout << endl << "  ";
  for (column=0;column<=7;column++) cout << (char) (((int)'a')+column);
  cout << endl << " ."; for (column=0;column<=7;column++) cout << '-';
  cout << "." << endl;
  for (row=7;row>=0;row--)
  { cout << 1+row << "|";
    for (column=0;column<=7;column++)
    { if (board[row][column])
      { Piece& piece = *(board[row][column]);
        char pieceCharacter;
        switch (piece.type)
        { case PAWN  : pieceCharacter='P'; break;
          case CASTLE: pieceCharacter='C'; break;
          case KNIGHT: pieceCharacter='N'; break;
          case BISHOP: pieceCharacter='B'; break;
          case QUEEN : pieceCharacter='Q'; break;
          case KING  : pieceCharacter='K'; break;
        }
        if (piece.colour == WHITE)
          pieceCharacter = (char) ((int) pieceCharacter + (int) 'a' - (int) 'A');
        cout << pieceCharacter;
      }
      else cout << ' ';
    }
    cout << "|" << 1+row << "   ";
    switch (row)
    { case 7: cout << "Black is upper case: PCNBQK"; break;
      case 6: cout << "P = Pawn";                    break;
      case 5: cout << "C = Castle";                  break;
      case 4: cout << "N = kNight";                  break;
      case 3: cout << "B = Bishop";                  break;
      case 2: cout << "Q = Queen";                   break;
      case 1: cout << "K = King";                    break;
      case 0: cout << "White is lower case: pcnbqk"; break;
    }
    cout << endl;
  }
  cout << " .";
  for (column=0;column<=7;column++) cout << '-'; cout << "." << endl << "  ";
  for (column=0;column<=7;column++) cout << (char) (((int)'a')+column);
  cout << endl;
}

//For the sake of this solution only, four global move variables:
int fromRow,fromColumn,toRow,toColumn;

void inputMove()
{ char fromColumnChar,toColumnChar;
  while (true)
  { cout << endl << "Please enter a move in the form" << endl
         << "FromRow FromColumn ToRow ToColumn, eg. 1 b 3 c :" << endl;
    cin >> fromRow >> fromColumnChar >> toRow >> toColumnChar;
    if (!cin.fail()) break;
    cerr << "Error - Bad input type" << endl;
    cin.clear();          // clear error flags
    cin.ignore(999,'\n'); // ignore rest of input
  }
  fromRow--; toRow--;
  fromColumn = ((int) fromColumnChar) - ((int) 'a');
  toColumn   = ((int) toColumnChar  ) - ((int) 'a');
}

void carryOutMove()
{
    // quick bounds-check (defensive)
    if (fromRow < 0 || fromRow > 7 || toRow < 0 || toRow > 7 ||
        fromColumn < 0 || fromColumn > 7 || toColumn < 0 || toColumn > 7)
    {
        cerr << "Move out of board bounds.\n";
        return;
    }

    Piece*& ptr_fromPiece = board[fromRow][fromColumn]; // reference to pointer at source
    Piece*& ptr_toPiece = board[toRow][toColumn];     // reference to pointer at destination

    // 1) Is there actually a piece to move?
    if (!ptr_fromPiece)
    {
        cout << "No piece at the source square. Move ignored.\n";
        return;
    }

    // 2) Are we trying to move to the same square?
    if (fromRow == toRow && fromColumn == toColumn)
    {
        cout << "Source and destination are the same. Move ignored.\n";
        return;
    }

    // 3) If there's a piece at the destination, handle capture
    if (ptr_toPiece)
    {
        // Prevent capturing your own piece
        if (ptr_toPiece->colour == ptr_fromPiece->colour)
        {
            cout << "Cannot capture your own piece. Move ignored.\n";
            return;
        }

        // Check if the captured piece is a king
        bool capturedKing = (ptr_toPiece->type == KING);

        // Free the captured piece's memory and clear the square
        delete ptr_toPiece;
        ptr_toPiece = nullptr;

        if (capturedKing)
            cout << "Congratulations! You captured the KING.\n";
        else
            cout << "Piece captured.\n";
    }

    // 4) Move the piece: copy pointer to destination, clear source
    ptr_toPiece = ptr_fromPiece;
    ptr_fromPiece = nullptr;
}



int main()
{ int r,c; for (r=0;r<8;r++) for (c=0;c<8;c++) board[r][c]=0; // board elements all 0
  putPlayersPieces(WHITE);
  putPlayersPieces(BLACK);
  while (true)
  { displayBoard();
    inputMove();
    carryOutMove();
  }
  return 0;
}
