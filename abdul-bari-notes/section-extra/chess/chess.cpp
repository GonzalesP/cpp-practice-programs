#include <iostream>
#include <memory>
#include <utility>
#include <vector>

// enum variables to keep track of object types/flag logic
enum playerColor { white, black };
enum pieceType { pawn, knight, bishop, rook, queen, king };
enum moveType { position, capture, enPassant, kingsideCastle, queensideCastle };

class Piece;  // read class info below

// type defs for readability: handling squares on a chess board and smart pointers to pieces
typedef int row;
typedef int col;
typedef std::pair<row, col> square;  // each square on the chessboard is represented by a row (0-7) and col (0-7)
typedef std::shared_ptr<Piece> PiecePtr;
// row 0 represents rank 8, row 1 represents rank 7 ... row 7 represents rank 1
// col 0 represents file a, col 1 represents file b ... col 7 represents file h

typedef std::pair<square, square> moveInput;  // startSquare, endSquare


// an abstract class that represents a chess piece - a base class
class Piece {
public:
    pieceType type;  // enum variable used for switch case logic (determine how to calculate a piece's list of moves)
    playerColor color;  // which player the piece belongs to
    square position;  // what coordinate the piece is in

    // Constructors
    Piece(pieceType type, playerColor color, square s);
    Piece(pieceType type, playerColor color, row row, col col);

    // Methods
    virtual void print(std::ostream& os) = 0;  // overloaded - each piece prints itself differently
    friend std::ostream& operator<<(std::ostream& os, PiecePtr p);
        // e.g., a white pawn is P, a black pawn is p, a white bishop is B, a black bishop is b
};

// derived classes from Piece - one for each kind of chess piece
class Pawn : public Piece {
public:
    bool hasMoved = false;  // flag used to determine if a pawn can move up two spaces or not

    Pawn(pieceType type, playerColor color, square s);
    Pawn(pieceType type, playerColor color, row row, col col);
    void print(std::ostream& os);
};
class Knight : public Piece {
public:
    Knight(pieceType type, playerColor color, square s);
    Knight(pieceType type, playerColor color, row row, col col);
    void print(std::ostream& os);
};
class Bishop : public Piece {
public:
    Bishop(pieceType type, playerColor color, square s);
    Bishop(pieceType type, playerColor color, row row, col col);
    void print(std::ostream& os);
};
class Rook : public Piece {
public:
    bool hasMoved = false;  // flag used to determine if castling is possible with this rook

    Rook(pieceType type, playerColor color, square s);
    Rook(pieceType type, playerColor color, row row, col col);
    void print(std::ostream& os);
};
class Queen : public Piece {
public:
    Queen(pieceType type, playerColor color, square s);
    Queen(pieceType type, playerColor color, row row, col col);
    void print(std::ostream& os);
};
class King : public Piece {
public:
    bool hasMoved = false;  // flag used to determine if castling is possible

    King(pieceType type, playerColor color, square s);
    King(pieceType type, playerColor color, row row, col col);
    void print(std::ostream& os);
};

// class representing a player's move
// instead of algebraic notation, this program relies on the chess board's coordinates
// the move type describes what kind of move is being executed
class Move {
public:
    moveType type;
    square start;
    square end;

    // Constructor
    Move(moveType type, square start, square end);

    friend std::ostream& operator<<(std::ostream& os, Move& m);
};


// class representing the game's chess board and all of its members/functions
class ChessBoard {
public:
    std::vector<std::vector<PiecePtr>> board;  // 8x8 2D vector representing a chessboard
    // each element either points to a derived Piece object (e.g., pawn, knight, etc.)
    // OR is a nullptr (indicating an empty square on the chessboard)

    std::vector<PiecePtr> whitePieces;  // list of player White's chess pieces (reduces lookup algorithms)
    std::vector<PiecePtr> blackPieces;  // list of player Black's chess pieces
    PiecePtr whiteKing;  // White's king piece (keep track of king pieces to more efficiently calculate checks/mate)
    PiecePtr blackKing;  // Black's king piece
    PiecePtr enPassantWindow = nullptr;
        // when a pawn moves forward two spaces, it may be captured via en passant if an opposing pawn is adjacent to it
        // enPassantWindow points to a pawn if the pawn moves forward two spaces (in its first move)
        // otherwise, if no such move was made (i.e., there was not a pawn that moved two spaces forward), the window is nullptr
    
    // example sequence #1
    // white moves a pawn from g2 to g4 (two spaces)
    // enPassantWindow points to the pawn that landed on g4
    // if black has a pawn on f4 or h4, they may be able to capture via en passant

    // example sequence #2
    // white moves a pawn from c2 to c4
    // enPassantWindow points to the pawn that landed on c4
    // black castles kingside (does not move a pawn forward two spaces)
    // enPassantWindow becomes nullptr (because no pawn can be captured by white via en passant)

    // each turn, the chess board will generate a list of the current player's legal moves.
    // for example, when white makes their first move at the start, they should have 20 legal moves.
    // (their 8 pawns can move up once or twice, and the two knights each have two squares to jump to)
    std::vector<Move> whiteLegalMoves;  // list of white's legal moves
    std::vector<Move> blackLegalMoves;  // list of black's legal moves

    playerColor playerTurn = white;  // indicates whose turn it is
    bool isCopyBoard = false;  // used in the logic for checking "future board states"
        // a future board state is created by copying a board's current state and modifying it by one move
        // isCopyBoard will be used when checking if a promotion move is legal (e.g., if moving a pawn to the 8th rank
        // puts a King under check, it is illegal, so you would not want to prompt the user for a promotion choice
        // when checking this board state)
        // isCopyBoard will be updated to true whenever the copy constructor is called
            // used when parsing LegalMoves

    // Constructors
    ChessBoard();  // fill board, whitePieces, blackPieces, whiteKing, blackKing, whiteLegalMoves, blackLegalMoves
    ChessBoard(ChessBoard& b);  // used to create a copy of the chess board's current state, which is then updated with a possible move
        // if the copy board's updated state results in an illegal game state, that possible move is not recognized as a legal move

    // Methods
    void initializeBoard();  // creates all starting chess board pieces (for both black and white)
    void createPiece(pieceType type, playerColor color, square s);  // creates a new chess piece (placed on the board, inserted into the player's list of pieces, etc.)
    void movePiece(square start, square end);  // updates a chess piece's position on the chess board and related data members
    void removePiece(square s);  // deletes all instances of the piece object (removed from the board, list of pieces, etc.)
    void promotePiece(playerColor color, square s);  // called when a pawn reaches the furthest rank from their starting position

    void updateBoard(Move m);  // updates the board (2D array of pieces) using the given Move m (e.g., move pieces/remove/etc.)

    // updateBoard() helper methods
    void updatePosition(Move m);  // moves a piece according to the Move m (piece moved from starting square to ending square)
    void updateCapture(Move m);  // removes a piece from a destination square, then moves the capturing piece to the same destination
    // void updatePromotion(Move m);  - old function
        // to account for a pawn possibly capturing AND promoting at the same time, the promote process will be moved
        // into the logic of updatePosition() and updateCapture()
        // furthermore, a new helper function will be used to handle the promotion logic (e.g., taking a piece type)
        // this helper function is called promotePiece(pieceType type, playerColor color, square s);
    void updateEnPassant(Move m);  // performs an en passant update to the board (one pawn is removed, another moves behind it)
    void updateKingsideCastle(Move m);  // performs a Kingside castle - startSquare points to WhiteKing or BlackKing
    void updateQueensideCastle(Move m);  // performs a Queenside castle

    void updateWhiteLegalMoves();  // before White's turn begins, this method calculates all of the possible AND legal moves white can make
    void updateBlackLegalMoves();  // calculate all of Black's legal moves
    int moveIndex(moveInput input, playerColor turn);  // moveIndex finds the index of a given move (if it exists in the player's list of lega moves)
        // if the move does not exist in their list of legal moves, moveIndex returns -1
        
    // updateLegalMoves() helper methods
    std::vector<Move> getPawnMoves(PiecePtr piece);  // piece is a Pawn object - generate all possible moves (move forward once/twice, en passant, etc.)
    std::vector<Move> getKnightMoves(PiecePtr piece);  // piece is a Knight - generate all possible moves (account for out of bounds squares)
    std::vector<Move> getBishopMoves(PiecePtr piece);  // piece is a Bishop
    std::vector<Move> getRookMoves(PiecePtr piece);  // piece is a Rook
    std::vector<Move> getQueenMoves(PiecePtr piece);  // piece is a Queen
    std::vector<Move> getKingMoves(PiecePtr piece);  // piece is a King
    // more helper methods
    bool enPassantAllowed(PiecePtr piece);  // piece is a Pawn - check if it meets the conditions of using en passant
    bool whiteKingsideCastleAllowed();  // check if White is allowed to castle kingside (White king hasn't moved, not in check, etc.)
    bool blackKingsideCastleAllowed();  // check if Black is allowed to castle kingside
    bool whiteQueensideCastleAllowed();  // check if White is allowed to castle queenside
    bool blackQueensideCastleAllowed();  // check if Black is allowed to castle queenside

    std::vector<square> getAttackSquares(playerColor color);  // goes through all of the player's pieces and gets all of the squares in their vision
    // getAttackSquares() helper methods
    std::vector<square> pawnAttackSquares(PiecePtr piece);  // pawn pieces will use this method to calculate their attack squares
    std::vector<square> knightAttackSquares(PiecePtr piece);  // calculates the attack squares of a knight
    std::vector<square> bishopAttackSquares(PiecePtr piece);  // calculates the attack squares of a bishop
    std::vector<square> rookAttackSquares(PiecePtr piece);  // calculates the attack squares of a rook
    std::vector<square> queenAttackSquares(PiecePtr piece);  // calculates the attack squares of a queen
    std::vector<square> kingAttackSquares(PiecePtr piece);  // calculates the attack squares of a king

    bool isInCheck(playerColor color);  // calculates if the given player is under check

    friend std::ostream& operator<<(std::ostream& os, ChessBoard& cb);  // used to print the chessboard as an 8x8 grid with chess pieces
};


// square operators
std::ostream& operator<<(std::ostream& os, square s);  // used to print a square as a coordinate {row, col}
bool operator==(square s1, square s2);  // used to compare two squares (see if they are the same coordinate)

moveInput stringToMoveInput(std::string input);  // user enters a string, which gets converted into moveInput
// e.g., "e2e4" (move piece from e2 to e4) translates to {{6,4},{4,4}}





int main() {
    ChessBoard game;  // main instance of the chess board (the ongoing game)

    // loop variables
    std::string userInput;  // user enters two coordinates: a starting and ending square (e.g. e2e4 - pawn from e2 to e4)
    moveInput move;  // contains the user's input in std::pair form (e.g. e2e4 -> {{6,4},{4,4}})
    int moveIndex;  // the index of the move a player chooses from their list of legal moves (-1 if the move is not in the list)
    while (game.whiteLegalMoves.size() > 0 && game.blackLegalMoves.size() > 0) {  // while both players still have legal moves, continue the game
        std::cout << game;  // print out the chess board's current state (8x8 grid with pieces represented as letters)
        switch (game.playerTurn) {  // depending on whose move it is, get their move input and update the chess board (if the move is legal)
            case white:  // if it's white's turn, get their move input and try to update the chess board
                try {
                    std::cout << "White's move: ";
                    std::cin >> userInput;  // get White's move input
                    move = stringToMoveInput(userInput);  // convert White's string input into a MoveInput data type
                    moveIndex = game.moveIndex(move, white);  // look through White's list of moves, find the index of the move input within the list
                    if (moveIndex == -1)  // if the move input is not found in White's list of legal moves (index is -1), throw an exception
                        throw 1;  // throw an exception
                    
                    game.updateBoard(game.whiteLegalMoves[moveIndex]);  // given a valid index in the list of legal moves, use White's given move input to update the board
                    game.playerTurn = black;  // after updating the board with White's move, it will be Black's turn next move
                    game.updateBlackLegalMoves();  // calculate Black's new list of legal moves after White's turn ends (an empty list results in checkmate/stalemate)
                }
                catch (...) {  // caught when White gives a MoveInput that is not in their list of legal moves
                    std::cout << "Invalid input/move." << std::endl;  // let White know that their input was invalid
                }
                break;  // end of logic for parsing White's turn
            case black:  // if it's black's turn, get their move input and try to update the chess board
                try {
                    std::cout << "Black's move: ";
                    std::cin >> userInput;  // get Black's move input
                    move = stringToMoveInput(userInput);  // convert Black's string input into a MoveInput data type
                    moveIndex = game.moveIndex(move, black);  // look through Black's list of moves, find the index of the move input within the list
                    if (moveIndex == -1)  // if the move input is not found in Black's list of legal moves (index is -1), throw an exception
                        throw 1;  // throw an exception
                    
                    game.updateBoard(game.blackLegalMoves[moveIndex]);  // given a valid index in the list of legal moves, use Black's given move input to update the board
                    game.playerTurn = white;  // after updating the board with Black's move, it will be White's turn next move
                    game.updateWhiteLegalMoves();
                }
                catch (...) {  // caught when Black gives a MoveInput that is not in their list of legal moves
                    std::cout << "Invalid input/move." << std::endl;  // let Black know that their input was invalid
                }
                break;  // end of logic for parsing Black's turn
        }
        std::cout << std::endl;
    }
    std::cout << game;  // when the game ends, print the final board state

    if (game.isInCheck(white) == true)  // if White is in check and has no more moves (because the game ended), they lose
        std::cout << "Black wins!" << std::endl;  // announce that Black wins the game
    else if (game.isInCheck(black) == true)  // if Black is in check and has no more moves, they lose
        std::cout << "White wins!" << std::endl;  // announce that White wins the game
    else  // if neither White or Black is in check, and one of them has run out of legal moves, then the game ends in a Stalemate
        std::cout << "Stalemate!" << std::endl;  // announce that the game ends in a stalemate


    // position and promote
    /*
    ChessBoard b2;
    std::cout << b2 << std::endl;

    std::vector<Move> moves2;
    // moves2.push_back(Move(, {, }, {, }));
    moves2.push_back(Move(position, {6, 4}, {4, 4}));  // e4
    moves2.push_back(Move(position, {1, 3}, {3, 3}));  // d5

    moves2.push_back(Move(capture, {4, 4}, {3, 3}));  // exd5
    moves2.push_back(Move(position, {1, 4}, {3, 4}));  // e5

    moves2.push_back(Move(enPassant, {3, 3}, {2, 4}));  //dxe6 e.p.
    moves2.push_back(Move(position, {1, 0}, {2, 0}));  // a6

    moves2.push_back(Move(capture, {2, 4}, {1, 5}));  // exf7
    moves2.push_back(Move(position, {0, 5}, {1, 4}));  // Be7

    // new: position and promote
    moves2.push_back(Move(position, {1, 5}, {0, 5}));  // f8[Q]

    for (Move m : moves2) {
        b2.updateBoard(m);
        std::cout << b2 << std::endl;
    }
    */

    // testing kingside castle
    /*
    ChessBoard b2;
    std::cout << b2 << std::endl;

    std::vector<Move> moves2;
    // moves2.push_back(Move(, {, }, {, }));
    moves2.push_back(Move(position, {6, 4}, {4, 4}));  // e4
    moves2.push_back(Move(position, {1, 4}, {3, 4}));  // e5

    moves2.push_back(Move(position, {7, 5}, {6, 4}));  // Be2
    moves2.push_back(Move(position, {0, 5}, {1, 4}));  // Be7

    moves2.push_back(Move(position, {7, 6}, {5, 5}));  // Nf3
    moves2.push_back(Move(position, {0, 6}, {2, 5}));  // Nf6

    moves2.push_back(Move(kingsideCastle, {7, 4}, {7, 6}));  // O-O
    moves2.push_back(Move(kingsideCastle, {0, 4}, {0, 6}));

    b2.updateBoard(moves2[0]);  std::cout << b2 << std::endl;
    b2.updateBoard(moves2[1]);  std::cout << b2 << std::endl;
    b2.updateBoard(moves2[2]);  std::cout << b2 << std::endl;
    b2.updateBoard(moves2[3]);  std::cout << b2 << std::endl;
    b2.updateBoard(moves2[4]);  std::cout << b2 << std::endl;
    b2.updateBoard(moves2[5]);  std::cout << b2 << std::endl;

    
    b2.playerTurn = white;
    b2.updateBoard(moves2[6]);
    std::cout << b2 << std::endl;

    b2.playerTurn = black;
    b2.updateBoard(moves2[7]);
    std::cout << b2 << std::endl;
    }
    */

    // testing queenside castle
    /*
    ChessBoard b3;
    std::cout << b3 << std::endl;

    std::vector<Move> moves3;
    // moves3.push_back(Move(, {, }, {, }));
    moves3.push_back(Move(position, {6, 3}, {5, 3}));  // d3
    moves3.push_back(Move(position, {1, 3}, {2, 3}));  // d6

    moves3.push_back(Move(position, {7, 2}, {5, 4}));  // Be3
    moves3.push_back(Move(position, {0, 2}, {2, 4}));  // Be6

    moves3.push_back(Move(position, {7, 1}, {5, 2}));  // Nc3
    moves3.push_back(Move(position, {0, 1}, {2, 2}));  // Nc6

    moves3.push_back(Move(position, {7, 3}, {6, 3}));  // Qd2
    moves3.push_back(Move(position, {0, 3}, {1, 3}));  // Qd7

    moves3.push_back(Move(queensideCastle, {7, 4}, {7, 2}));  // O-O-O
    moves3.push_back(Move(queensideCastle, {0, 4}, {0, 2}));  // O-O-O

    b3.updateBoard(moves3[0]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[1]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[2]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[3]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[4]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[5]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[6]);  std::cout << b3 << std::endl;
    b3.updateBoard(moves3[7]);  std::cout << b3 << std::endl;


    b3.playerTurn = white;
    b3.updateBoard(moves3[8]);
    std::cout << b3 << std::endl;

    b3.playerTurn = black;
    b3.updateBoard(moves3[9]);
    std::cout << b3 << std::endl;
    */

    return 0;
}  // end of main



// Square methods
std::ostream& operator<<(std::ostream& os, square s) {  // used to print a square's coordinate in the console
    std::cout << "{" << s.first << ", " << s.second << "}";  // e.g. {0, 0}
    return os;  // free the ostream after using it (<<)
}
bool operator==(square s1, square s2) {  // used to compare squares (same coordinates returns true)
    return s1.first == s2.first && s1.second == s2.second;  // squares are equal when their first and second coordinates match
}

moveInput stringToMoveInput(std::string input) {  // used to convert user input (string form) into a moveInput data structure
    // check for invalid strings
    if (input.size() != 4)  // each move needs 4 characters: 2 for the starting square, 2 for the destination square
        throw 1;  // throw an exception if there are not exactly four characters
    else if (input[3] - '0' < 1 || input[3] - '0' > 8)  // destination square's rank needs to be 1-8
        throw 1;  // throw an exception if the destination square's rank is invalid
    else if (input[1] - '0' < 1 || input[1] - '0' > 8)  // starting square's rank needs to be 1-8
        throw 1;  // throw an exception if the starting square's rank is invalid
    else if (input[2] < 65 || (input[2] > 72 && input[2] < 97) || input[2] > 104)  // file needs to be A-H or a-h
        throw 1;  // throw an exception if the destination square's file is invalid
    else if (input[0] < 65 || (input[0] > 72 && input[0] < 97) || input[0] > 104)  // file needs to be A-H or a-h
        throw 1;  // throw an exception if the starting square's file is invalid
    
    // convert the input (string) into square data types
    square start;  // first part of the string input
    square end;  // second part of the string input
    if (input[0] <= 72) {  // start square has capital letter for file
        start = {8 - (input[1] - '0'), input[0] - 65};  // e.g., A1 is converted into {0,7}
    }
    else {  // start square has lowercase letter for file
        start = {8 - (input[1] - '0'), input[0] - 97};  // e.g., a1 is converted into {0,7}
    }

    if (input[2] <= 72) {  // end square has capital letter for file
        end = {8 - (input[3] - '0'), input[2] - 65};  // e.g., A1 is converted into {0,7}
    }
    else {  // end square has lowercase letter for file
        end = {8 - (input[3] - '0'), input[2] - 97};  // e.g., a1 is converted into {0,7}
    }

    return {start, end};  // return the user's input in a new data type
}

// end of Square methods


// Piece methods
Piece::Piece(pieceType type, playerColor color, square s) {  // constructor for piece objects
    this->type = type;  // take in type parameter
    this->color = color;  // take in color parameter
    this->position = s;  // take in position parameter
}
Piece::Piece(pieceType type, playerColor color, row row, col col) : Piece(type, color, {row, col}) {}
// second constructor, in case code enters row + col instead of {row, col} (square)

std::ostream& operator<<(std::ostream& os, PiecePtr p) {  // print a piece
    p->print(os);  // call the print function of the piece (should return a letter resembling the piece)
    return os;  // return the ostream for reuse
}

// end of Piece methods


// Pawn methods
Pawn::Pawn(pieceType type, playerColor color, square s) : Piece(type, color, s) {}  // constructor for Pawn objcts (inherits Piece)
Pawn::Pawn(pieceType type, playerColor color, row row, col col) : Pawn(type, color, {row, col}) {}  // second constructor for Pawns (non-square input)

void Pawn::print(std::ostream& os) {  // method to print Pawn (white is uppercase, black is lowercase)
    switch(color) {  // determine whether to print in caps or lowercase
        case white:  // if the piece is white, it will be a capital P
            os << "P";  // print capital P
            break;  // end logic for white pawns
        case black:  // if the piece is black, it will be a lowercase p
            os << "p";  // print lowercase p
            break;  // end logic for black pawns
    }  // end logic of switch statement
}  // end of Pawn print method

// Knight methods
Knight::Knight(pieceType type, playerColor color, square s) : Piece(type, color, s) {}  // constructor for Knight objects (inherits Piece)
Knight::Knight(pieceType type, playerColor color, row row, col col) : Knight(type, color, {row, col}) {}  // second constructor for Knights

void Knight::print(std::ostream& os) {  // method to print Knight (white uppercase, black lowercase)
    switch(color) {  // determine whether to print in caps or lowercase
        case white:  // if the piece is white, it will be a capital N
            os << "N";  // print capital N
            break;  // end logic for white knights
        case black:  // if the piece is black, it will be a lowercase n
            os << "n";  // print lowercase n
            break;  // end logic for black knights
    }  // end logic of switch statement
}  // end of Knight print method

Bishop::Bishop(pieceType type, playerColor color, square s) : Piece(type, color, s) {}  // constructor for Bishop objects (inherits Piece)
Bishop::Bishop(pieceType type, playerColor color, row row, col col) : Bishop(type, color, {row, col}) {}  // second constructor for Bishops

void Bishop::print(std::ostream& os) {  // method to print Bishop (white uppercase, black lowercase)
    switch(color) {  // determine whether to print in caps or lowercase
        case white:  // if the piece is white, it will be a capital B
            os << "B";  // print capital B
            break;  // end logic for white bishops
        case black:  // if the piece is black, it will be a lowercase b
            os << "b";  // print lowercase b
            break;  // end logic for black bishops
    }  // end logic of switch statement
}  // end of Bishop print method

Rook::Rook(pieceType type, playerColor color, square s) : Piece(type, color, s) {}  // constructor for Rook objects (inherits Piece)
Rook::Rook(pieceType type, playerColor color, row row, col col) : Rook(type, color, {row, col}) {}  // second constructor for Rooks

void Rook::print(std::ostream& os) {  // method to print Rook (white uppercase, black lowercase)
    switch(color) {  // determine whether to print in caps or lowercase
        case white:  // if the piece is white, it will be a capital R
            os << "R";  // print capital R
            break;  // end logic for white rooks
        case black:  // if the piece is black, it will be a lowercase r
            os << "r";  // print lowercase r
            break;  // end logic for black rooks
    }  // end logic of switch statement
}  // end of Rook print method

Queen::Queen(pieceType type, playerColor color, square s) : Piece(type, color, s) {}  // constructor for Queen objects (inherits Piece)
Queen::Queen(pieceType type, playerColor color, row row, col col) : Queen(type, color, {row, col}) {}  // second constructor for Queens

void Queen::print(std::ostream& os) {  // method to print Queen (white uppercase, black lowercase)
    switch(color) {  // determine whether to print in caps or lowercase
        case white:  // if the piece is white, it will be a capital Q
            os << "Q";  // print capital Q
            break;  // end logic for white queens
        case black:  // if the piece is black, it will be a lowercase q
            os << "q";  // print lowercase q
            break;  // end logic for black queens
    }  // end logic of switch statement
}  // end of Queen print method

King::King(pieceType type, playerColor color, square s) : Piece(type, color, s) {}  // constructor for King objects (inherits Piece)
King::King(pieceType type, playerColor color, row row, col col) : King(type, color, {row, col}) {}  // second constructor for Kings

void King::print(std::ostream& os) {  // method to print King (white uppercase, black lowercase)
    switch(color) {  // determine whether to print in caps or lowercase
        case white:  // if the piece is white, it will be a capital K
            os << "K";  // print capital K
            break;  // end logic for white kings
        case black:  // if the piece is black, it will be a lowercase k
            os << "k";  // print lowercase k
            break;  // end logic for black kings
    }  // end logic of switch statement
}  // end of King print method


// Move methods
Move::Move(moveType type, square start, square end) {  // constructor for move objects
    this->type = type;  // take in type parameter
    this->start = start;  // take in start parameter
    this->end = end;  // take in end parameter
}  // end of Move constructor

std::ostream& operator<<(std::ostream& os, Move& m) {  // method to print Moves
    switch (m.type) {  // print type of move using switch statement
        case position:  // if the move is a position move, print 'position'
            os << "{position, ";  // print 'position' for the move type
            break;  // end logic for position moves
        case capture:  // if the move is a capture move, print 'capture'
            os << "{capture, ";  // print 'capture' for the move type
            break;  // end logic for capture moves
        case enPassant:  // if the move is an en passant, print 'en passant'
            os << "{enPassant, ";  // print 'enPassant' for the move type
            break;  // end logic for en passant moves
        case kingsideCastle:  // if the move is a kingside castle, print 'kingside castle'
            os << "{kingsideCastle, ";  // print 'kingsideCastle' for the move type
            break;  // end logic for kingside castle moves
        case queensideCastle:  // if the move is a queenside castle, print 'queenside castle'
            os << "{queensideCastle, ";  // print 'queensideCastle' for the move type
            break;  // end logic for queenside castle moves
    }  // end logic of switch statement
    os << m.start << ", " << m.end << "}";  // print move coordinates
    return os;  // return the ostream for reuse
}  // end of printing method for Moves


// Board methods
ChessBoard::ChessBoard() {  // constructor for ChessBoard - used when creating a brand new board (game first starts)
    // fill board + whitePieces + blackPieces
    initializeBoard();  // call the initialize board method

    // save white king
    whiteKing = board[7][4];  // e1 - save location of white king for chess board's pointer

    // save black king
    blackKing = board[0][4];  // e8 - save location of black king for chess board's pointer

    // get white legal moves
    updateWhiteLegalMoves();  // update the list of white's legal moves

    // get black legal moves
    updateBlackLegalMoves();  // update the list of black's legal moves
}  // end of ChessBoard default constructor
ChessBoard::ChessBoard(ChessBoard& chessBoard) {  // copy constructor for ChessBoard - used to calculate future board states
    isCopyBoard = true;  // when a chess board is created using the copy constructor, set its "isCopyBoard" to true to flag it as a copy

    // make board DEEP copy of b
    board = std::vector<std::vector<PiecePtr>> (8, std::vector<PiecePtr> (8, nullptr));
    // a copy board needs its own pointers. using the same pointers as the original will point to the original's pieces
    // the copy board needs to refer to its own pieces (separate)

    // copy all of chessBoard's pieces (on this->board and this->whitePieces+blackPieces)
    for (PiecePtr piece : chessBoard.whitePieces) {  // for all white pieces
        createPiece(piece->type, piece->color, piece->position);  // create a new piece for the copy board with the same info as 'piece' (from og board)
        whitePieces.push_back(board[piece->position.first][piece->position.second]);  // add the new (copy) piece to the copy board's list of white pieces
        if (piece->type == king)  // white king
            whiteKing = board[piece->position.first][piece->position.second];  // if the copied piece is the white king, save its pointer to (copy board's) whiteKing
    }
    for (PiecePtr piece : chessBoard.blackPieces) {  // for all black pieces
        createPiece(piece->type, piece->color, piece->position);  // create a new piece for the copy board with the same info as 'piece' (from og board)
        blackPieces.push_back(board[piece->position.first][piece->position.second]);  // add the new (copy) piece to the copy board's list of black pieces
        if (piece->type == king)  // black king
            blackKing = board[piece->position.first][piece->position.second];  // if the copied piece is the black king, save its pointer to (copy board's) blackKing
    }

    // get white legal moves - BASED ON DEEP COPY!
    whiteLegalMoves = chessBoard.whiteLegalMoves;  // copy the list of white's legal moves (don't need pointers - just use = operator)

    // get black legal moves - BASED ON DEEP COPY!
    blackLegalMoves = chessBoard.blackLegalMoves;  // copy the list of black's legal moves
}  // end of ChessBoard copy constructor

void ChessBoard::initializeBoard() {  // sets up the board at the very beginning of the game (places pieces, etc.)
    board = std::vector<std::vector<PiecePtr>> (8, std::vector<PiecePtr> (8, nullptr));  // create an 8x8 array of piece pointers

    // a8 - h8
    createPiece(rook, black, {0, 0});  // black's queenside rook (a8)
    createPiece(knight, black, {0, 1});  // black's queenside knight (b8)
    createPiece(bishop, black, {0, 2});  // black's queenside bishop (c8)
    createPiece(queen, black, {0, 3});  // black's queen (d8)
    createPiece(king, black, {0, 4});  // black's king (e8)
    createPiece(bishop, black, {0, 5});  // black's kingside bishop (f8)
    createPiece(knight, black, {0, 6});  // black's kingside knight (g8)
    createPiece(rook, black, {0, 7});  // black's kingside rook (h8)

    // a7-h7
    createPiece(pawn, black, {1, 0});  //  black's a pawn (a7)
    createPiece(pawn, black, {1, 1});  // black's b pawn (b7)
    createPiece(pawn, black, {1, 2});  // black's c pawn (c7)
    createPiece(pawn, black, {1, 3});  // black's d pawn (d7)
    createPiece(pawn, black, {1, 4});  // black's e pawn (e7)
    createPiece(pawn, black, {1, 5});  // black's f pawn (f7)
    createPiece(pawn, black, {1, 6});
    createPiece(pawn, black, {1, 7});

    // a2-h2
    createPiece(pawn, white, {6, 0});
    createPiece(pawn, white, {6, 1});
    createPiece(pawn, white, {6, 2});
    createPiece(pawn, white, {6, 3});
    createPiece(pawn, white, {6, 4});
    createPiece(pawn, white, {6, 5});
    createPiece(pawn, white, {6, 6});
    createPiece(pawn, white, {6, 7});

    // a1-h1
    createPiece(rook, white, {7, 0});
    createPiece(knight, white, {7, 1});
    createPiece(bishop, white, {7, 2});
    createPiece(queen, white, {7, 3});
    createPiece(king, white, {7, 4});
    createPiece(bishop, white, {7, 5});
    createPiece(knight, white, {7, 6});
    createPiece(rook, white, {7, 7});
}

void ChessBoard::createPiece(pieceType type, playerColor color, square s) {
    PiecePtr newPiece;
    switch (type) {
        case pawn:
            newPiece = std::make_shared<Pawn>(type, color, s);
            break;
        case knight:
            newPiece = std::make_shared<Knight>(type, color, s);
            break;
        case bishop:
            newPiece = std::make_shared<Bishop>(type, color, s);
            break;
        case rook:
            newPiece = std::make_shared<Rook>(type, color, s);
            break;
        case queen:
            newPiece = std::make_shared<Queen>(type, color, s);
            break;
        case king:
            newPiece = std::make_shared<King>(type, color, s);
            break;
    }
    board[s.first][s.second] = newPiece;
    switch (color) {
        case white:
            whitePieces.push_back(newPiece);
            break;
        case black:
            blackPieces.push_back(newPiece);
            break;
    }
}
void ChessBoard::movePiece(square start, square end) {
    PiecePtr piece = board[start.first][start.second];
    board[end.first][end.second] = piece;
    board[start.first][start.second] = nullptr;

    piece->position = end;
}
void ChessBoard::removePiece(square s) {
    PiecePtr piece = board[s.first][s.second];

    // remove from board
    board[s.first][s.second] = nullptr;

    // remove from pieces (list)
    int pieceIndex = 0;
    switch (piece->color) {
        case white:
            for (int p = 0; p < whitePieces.size(); p++) {
                if (piece == whitePieces[p]) {
                    pieceIndex = p;
                    break;
                }
            }
            whitePieces.erase(whitePieces.begin() + pieceIndex);
            break;
        case black:
            for (int p = 0; p < blackPieces.size(); p++) {
                if (piece == blackPieces[p]) {
                    pieceIndex = p;
                    break;
                }
            }
            blackPieces.erase(blackPieces.begin() + pieceIndex);
            break;
    }
}
void ChessBoard::promotePiece(playerColor color, square s) {  // s - endSquare (8th rank), indicates where pawn landed (and will be replaced)
    removePiece(s);  // remove the Pawn

    // get input on what piece to create: N, B, R, Q
    bool validInput = false;
    char pieceInput;
    while (!validInput) {
        try {
            std::cout << "Choose a piece type to promote to (N, B, R, Q): ";
            std::cin >> pieceInput;
            if (pieceInput != 'N' && pieceInput != 'B' && pieceInput != 'R' && pieceInput != 'Q') {
                throw 1;
            }
            validInput = true;
        }
        catch (...) {
            std::cout << "Invalid input for pawn promotion." << std::endl;
        }
    }

    // create the new piece
    switch (pieceInput) {
        case 'N':
            createPiece(knight, color, s);
            break;
        case 'B':
            createPiece(bishop, color, s);
            break;
        case 'R':
            createPiece(rook, color, s);
            break;
        case 'Q':
            createPiece(queen, color, s);
            break;
    }
}


void ChessBoard::updateBoard(Move m) {
    switch (m.type) {
        case position:
            updatePosition(m);
            break;
        case capture:
            updateCapture(m);
            break;
        // case promotion:
        //     updatePromotion(m);
        //     break;
        case enPassant:
            updateEnPassant(m);
            break;
        case kingsideCastle:
            updateKingsideCastle(m);
            break;
        case queensideCastle:
            updateQueensideCastle(m);
            break;
    }
}
// updateBoard() helper methods
void ChessBoard::updatePosition(Move m) {  // be sure to check if piece is Rook/King to update castle flag, and enPassantWindow
    // check if piece is Pawn/King/Rook for hasMoved flag
    PiecePtr piece = board[m.start.first][m.start.second];
    
    if (piece->type == pawn) {
        std::shared_ptr<Pawn> pawnPtr = std::dynamic_pointer_cast<Pawn>(piece);  // turn PiecePtr into PawnPtr
        if (pawnPtr->hasMoved == false) {
            pawnPtr->hasMoved = true;

            // if pawn moves up/down twice, it is in the enPassantWindow
            switch (pawnPtr->color) {
                case white:
                    if (m.end.first == m.start.first - 2)  // pawn moved twice -> enter ep window
                        enPassantWindow = piece;
                    else
                        enPassantWindow = nullptr;  // regular position move (pawn moves up once) -> clear window
                    break;
                case black:
                    if (m.end.first == m.start.first + 2)
                        enPassantWindow = piece;
                    else
                        enPassantWindow = nullptr;
                    break;
            }

            movePiece(m.start, m.end);
            return;  // end early to prevent clearing enPassantWindow prematurely (for pawn)
        }
    }
    else if (piece->type == rook) {
        std::shared_ptr<Rook> rookPtr = std::dynamic_pointer_cast<Rook>(piece);  // turn PiecePtr into PawnPtr
        if (rookPtr->hasMoved == false) {
            rookPtr->hasMoved = true;
        }
    }
    else if (piece->type == king) {
        std::shared_ptr<King> kingPtr = std::dynamic_pointer_cast<King>(piece);  // turn PiecePtr into PawnPtr
        if (kingPtr->hasMoved == false) {
            kingPtr->hasMoved = true;
        }
    }

    enPassantWindow = nullptr;
    movePiece(m.start, m.end);

    // check if piece was a pawn and if it landed on 1st/8th rank for promotion (row 7 or 0)
    // exception: if board is a copy board (i.e., being used to check the validity of Move m, do not call promotion)
    // promotion should only be called when a Move is executed on the actual game board (not a copy/future state board)
    if (isCopyBoard == false && std::dynamic_pointer_cast<Pawn>(piece) != nullptr) {
        switch (piece->color) {
            // white pawn promotes on 8th rank (row 0)
            case white:
                if (piece->position.first == 0)
                    promotePiece(white, piece->position);
                break;
            // black pawn promotes on 1st rank (row 7)
            case black:
                if (piece->position.first == 7)
                    promotePiece(black, piece->position);
                break;
        }
    }
}
void ChessBoard::updateCapture(Move m) {
    // check if piece is Pawn/King/Rook for hasMoved flag
    PiecePtr piece = board[m.start.first][m.start.second];

    if (piece->type == pawn) {
        std::shared_ptr<Pawn> pawnPtr = std::dynamic_pointer_cast<Pawn>(piece);  // turn PiecePtr into PawnPtr
        if (pawnPtr->hasMoved == false) {
            pawnPtr->hasMoved = true;
        }
    }
    else if (piece->type == rook) {
        std::shared_ptr<Rook> rookPtr = std::dynamic_pointer_cast<Rook>(piece);  // turn PiecePtr into PawnPtr
        if (rookPtr->hasMoved == false) {
            rookPtr->hasMoved = true;
        }
    }
    else if (piece->type == king) {
        std::shared_ptr<King> kingPtr = std::dynamic_pointer_cast<King>(piece);  // turn PiecePtr into PawnPtr
        if (kingPtr->hasMoved == false) {
            kingPtr->hasMoved = true;
        }
    }
    
    enPassantWindow = nullptr;
    removePiece(m.end);
    movePiece(m.start, m.end);

    // check if piece was a pawn and if it landed on 1st/8th rank for promotion (row 7 or 0)
    // exception: if board is a copy board (i.e., being used to check the validity of Move m, do not call promotion)
    // promotion should only be called when a Move is executed on the actual game board (not a copy/future state board)
    if (isCopyBoard == false && std::dynamic_pointer_cast<Pawn>(piece) != nullptr) {
        switch (piece->color) {
            // white pawn promotes on 8th rank (row 0)
            case white:
                if (piece->position.first == 0)
                    promotePiece(white, piece->position);
                break;
            // black pawn promotes on 1st rank (row 7)
            case black:
                if (piece->position.first == 7)
                    promotePiece(black, piece->position);
                break;
        }
    }
}
// void ChessBoard::updatePromotion(Move m) {
//     enPassantWindow = nullptr;
//     removePiece(m.start);  // remove the pawn at m.start (e.g. e7)
    
//     // get input on what piece to create: N, B, R, Q
//     bool validInput = false;
//     char pieceInput;
//     while (!validInput) {
//         try {
//             std::cout << "Choose a piece type to promote to (N, B, R, Q): ";
//             std::cin >> pieceInput;
//             if (pieceInput != 'N' && pieceInput != 'B' && pieceInput != 'R' && pieceInput != 'Q') {
//                 throw 1;
//             }
//             validInput = true;
//         }
//         catch (...) {
//             std::cout << "Invalid input for pawn promotion." << std::endl;
//         }
//     }

//     // create the new piece
//     switch (pieceInput) {
//         case 'N':
//             createPiece(knight, playerTurn, m.end);
//             break;
//         case 'B':
//             createPiece(bishop, playerTurn, m.end);
//             break;
//         case 'R':
//             createPiece(rook, playerTurn, m.end);
//             break;
//         case 'Q':
//             createPiece(queen, playerTurn, m.end);
//             break;
//     }
//     // Note to self: using the Move class to generalize player inputs
//     // may have been an oversight, because certain information is truncated
//     // (e.g., the Move class does not contain data describing what kind of piece
//     // a player may want to promote to when making a promotion move, nor does it
//     // contain data describing what color the future piece will be - which is why
//     // playerTurn had to be added to ChessBoard)
//     // something to keep in mind when designing future programs ):
// }
void ChessBoard::updateEnPassant(Move m) {  // check enPassantWindow
    enPassantWindow = nullptr;
    movePiece(m.start, m.end);  // move pawn behind captured pawn

    // captured pawn is in the SAME column (file), 1 rank below/above (depending on color) AFTER pawn moves (m.end)
    // when White uses enPassant, their pawn lands in the 6th rank (row 2) - i.e., the captured pawn was in row 3
    // when Black uses enPassant, their pawn lands in the 3rd rank (row 5) - the captured pawn was in row 4

    // remove the captured pawn based on who is using enPassant
    switch (playerTurn) {
        case white:  // captured pawn is in row 3, same column as white pawn's destination
            removePiece({3, m.end.second});
            break;
        case black:
            removePiece({4, m.end.second});
            break;
    }
}
void ChessBoard::updateKingsideCastle(Move m) {
    enPassantWindow = nullptr;

    // first, check who is using O-O. then, update the king and kingside rook (hasMoved = true). last, update the board with O-O
    std::shared_ptr<King> kingPtr;
    std::shared_ptr<Rook> rookPtr;  // kingside rook
    switch (playerTurn) {
        case white:
            kingPtr = std::dynamic_pointer_cast<King>(whiteKing);
            rookPtr = std::dynamic_pointer_cast<Rook>(board[7][7]);
            kingPtr->hasMoved = true;
            rookPtr->hasMoved = true;
            movePiece({7, 4}, {7, 6});  // white king moves two files right
            movePiece({7, 7}, {7, 5});  // rook jumps over white king
            break;
        case black:
            kingPtr = std::dynamic_pointer_cast<King>(blackKing);
            rookPtr = std::dynamic_pointer_cast<Rook>(board[0][7]);
            kingPtr->hasMoved = true;
            rookPtr->hasMoved = true;
            movePiece({0, 4}, {0, 6});  // white king moves two files right
            movePiece({0, 7}, {0, 5});  // rook jumps over white king
            break;
    }
}
void ChessBoard::updateQueensideCastle(Move m) {  // startSquare points to WhiteKing or BlackKing
    enPassantWindow = nullptr;
    
    // first, check who is using O-O. then, update the king and kingside rook (hasMoved = true). last, update the board with O-O
    std::shared_ptr<King> kingPtr;
    std::shared_ptr<Rook> rookPtr;  // kingside rook
    switch (playerTurn) {
        case white:
            kingPtr = std::dynamic_pointer_cast<King>(whiteKing);
            rookPtr = std::dynamic_pointer_cast<Rook>(board[7][0]);
            kingPtr->hasMoved = true;
            rookPtr->hasMoved = true;
            movePiece({7, 4}, {7, 2});  // white king moves two files right
            movePiece({7, 0}, {7, 3});  // rook jumps over white king
            break;
        case black:
            kingPtr = std::dynamic_pointer_cast<King>(blackKing);
            rookPtr = std::dynamic_pointer_cast<Rook>(board[0][0]);
            kingPtr->hasMoved = true;
            rookPtr->hasMoved = true;
            movePiece({0, 4}, {0, 2});  // white king moves two files right
            movePiece({0, 0}, {0, 3});  // rook jumps over white king
            break;
    }
}


void ChessBoard::updateWhiteLegalMoves() {  // LegalMoves.clear() + for each piece calculate moves + remove illegal moves
    std::vector<Move> pieceMoves;

    whiteLegalMoves.clear();
    for (PiecePtr piece : whitePieces) {
        pieceMoves.clear();
        switch (piece->type) {
            case pawn:
                pieceMoves = getPawnMoves(piece);
                break;
            case knight:
                pieceMoves = getKnightMoves(piece);
                break;
            case bishop:
                pieceMoves = getBishopMoves(piece);
                break;
            case rook:
                pieceMoves = getRookMoves(piece);
                break;
            case queen:
                pieceMoves = getQueenMoves(piece);
                break;
            case king:
                pieceMoves = getKingMoves(piece);
                break;
        }
        whiteLegalMoves.insert(whiteLegalMoves.end(), pieceMoves.begin(), pieceMoves.end());
    }
    // remove illegal moves
    for (int move = whiteLegalMoves.size() - 1; move >= 0; move--) {
        ChessBoard futureState(*this);
        futureState.updateBoard(whiteLegalMoves[move]);
        if (futureState.isInCheck(white) == true) {  // white move puts white king in check -> illegal
            whiteLegalMoves.erase(whiteLegalMoves.begin() + move);
        }
    }
}
void ChessBoard::updateBlackLegalMoves() {
    std::vector<Move> pieceMoves;

    blackLegalMoves.clear();
    for (PiecePtr piece : blackPieces) {
        pieceMoves.clear();
        switch (piece->type) {
            case pawn:
                pieceMoves = getPawnMoves(piece);
                break;
            case knight:
                pieceMoves = getKnightMoves(piece);
                break;
            case bishop:
                pieceMoves = getBishopMoves(piece);
                break;
            case rook:
                pieceMoves = getRookMoves(piece);
                break;
            case queen:
                pieceMoves = getQueenMoves(piece);
                break;
            case king:
                pieceMoves = getKingMoves(piece);
                break;
        }
        blackLegalMoves.insert(blackLegalMoves.end(), pieceMoves.begin(), pieceMoves.end());
    }
    // remove illegal moves
    for (int move = blackLegalMoves.size() - 1; move >= 0; move--) {
        ChessBoard futureState(*this);
        futureState.updateBoard(blackLegalMoves[move]);
        if (futureState.isInCheck(black) == true) {  // white move puts white king in check -> illegal
            blackLegalMoves.erase(blackLegalMoves.begin() + move);
        }
    }
}
// return the index where the given moveInput appears in the player's legal moves
// if it is not in legal moves, return -1 (index not found)
int ChessBoard::moveIndex(moveInput input, playerColor turn) {
    switch (turn) {
        case white:
            for (int m = 0; m < whiteLegalMoves.size(); m++) {
                Move move = whiteLegalMoves[m];
                if (input == moveInput{move.start, move.end})
                    return m;
            }
            break;
        case black:
            for (int m = 0; m < blackLegalMoves.size(); m++) {
                Move move = blackLegalMoves[m];
                if (input == moveInput{move.start, move.end})
                    return m;
            }
            break;
    }
    return -1;
}
// updateLegalMoves() helper methods
std::vector<Move> ChessBoard::getPawnMoves(PiecePtr piece) {
    std::vector<Move> moves;
    std::shared_ptr<Pawn> pawn = std::dynamic_pointer_cast<Pawn>(piece);
    square pos = pawn->position;
    switch(pawn->color) {
        case white:
            // position moves
            if (board[pos.first - 1][pos.second] == nullptr) {
                moves.push_back(Move(position, pos, {pos.first - 1, pos.second}));
                if (pawn->hasMoved == false && board[pos.first - 2][pos.second] == nullptr)
                    moves.push_back(Move(position, pos, {pos.first - 2, pos.second}));
            }
            // capture moves
            if (pos.second - 1 >= 0 &&
                board[pos.first - 1][pos.second - 1] != nullptr &&
                board[pos.first - 1][pos.second - 1]->color == black) {
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second - 1}));
            }
            if (pos.second + 1 <= 7 &&
                board[pos.first - 1][pos.second + 1] != nullptr &&
                board[pos.first - 1][pos.second + 1]->color == black) {
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second + 1}));
            }
            // enPassant
            if (enPassantAllowed(piece) == true)
                moves.push_back(Move(enPassant, pos, {pos.first - 1, enPassantWindow->position.second}));
            break;
        case black:
            // position moves
            if (board[pos.first + 1][pos.second] == nullptr) {
                moves.push_back(Move(position, pos, {pos.first + 1, pos.second}));
                if (pawn->hasMoved == false && board[pos.first + 2][pos.second] == nullptr)
                    moves.push_back(Move(position, pos, {pos.first + 2, pos.second}));
            }
            // capture moves
            if (pos.second - 1 >= 0 &&
                board[pos.first + 1][pos.second - 1] != nullptr &&
                board[pos.first + 1][pos.second - 1]->color == white) {
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second - 1}));
            }
            if (pos.second + 1 <= 7 &&
                board[pos.first + 1][pos.second + 1] != nullptr &&
                board[pos.first + 1][pos.second + 1]->color == white) {
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second + 1}));
            }
            // enPassant
            if (enPassantAllowed(piece) == true)
                moves.push_back(Move(enPassant, pos, {pos.first - 1, enPassantWindow->position.second}));
            break;
    }
    return moves;
}
std::vector<Move> ChessBoard::getKnightMoves(PiecePtr piece) {
    std::vector<Move> moves;
    square pos = piece->position;
    if (pos.first - 2 >= 0) {
        if (pos.second - 1 >= 0) {
            if (board[pos.first - 2][pos.second - 1] == nullptr)
                moves.push_back(Move(position, pos, {pos.first - 2, pos.second - 1}));
            else if (board[pos.first - 2][pos.second - 1]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first - 2, pos.second - 1}));
        }
        if (pos.second + 1 <= 7) {
            if (board[pos.first - 2][pos.second + 1] == nullptr)
                moves.push_back(Move(position, pos, {pos.first - 2, pos.second + 1}));
            else if (board[pos.first - 2][pos.second + 1]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first - 2, pos.second + 1}));
        }
    }
    if (pos.first - 1 >= 0) {
        if (pos.second - 2 >= 0) {
            if (board[pos.first - 1][pos.second - 2] == nullptr)
                moves.push_back(Move(position, pos, {pos.first - 1, pos.second - 2}));
            else if (board[pos.first - 1][pos.second - 2]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second - 2}));
        }
        if (pos.second + 2 <= 7) {
            if (board[pos.first - 1][pos.second + 2] == nullptr)
                moves.push_back(Move(position, pos, {pos.first - 1, pos.second + 2}));
            else if (board[pos.first - 1][pos.second + 2]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second + 2}));
        }
    }
    if (pos.first + 1 <= 7) {
        if (pos.second - 2 >= 0) {
            if (board[pos.first + 1][pos.second - 2] == nullptr)
                moves.push_back(Move(position, pos, {pos.first + 1, pos.second - 2}));
            else if (board[pos.first + 1][pos.second - 2]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first + 1, pos.second - 2}));
        }
        if (pos.second + 2 <= 7) {
            if (board[pos.first + 1][pos.second + 2] == nullptr)
                moves.push_back(Move(position, pos, {pos.first + 1, pos.second + 2}));
            else if (board[pos.first + 1][pos.second + 2]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first + 1, pos.second + 2}));
        }
    }
    if (pos.first + 2 <= 7) {
        if (pos.second - 1 >= 0) {
            if (board[pos.first + 2][pos.second - 1] == nullptr)
                moves.push_back(Move(position, pos, {pos.first + 2, pos.second - 1}));
            else if (board[pos.first + 2][pos.second - 1]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first + 2, pos.second - 1}));
        }
        if (pos.second + 1 <= 7) {
            if (board[pos.first + 2][pos.second + 1] == nullptr)
                moves.push_back(Move(position, pos, {pos.first + 2, pos.second + 1}));
            else if (board[pos.first + 2][pos.second + 1]->color != piece->color)
                moves.push_back(Move(capture, pos, {pos.first + 2, pos.second + 1}));
        }
    }
    return moves;
}
std::vector<Move> ChessBoard::getBishopMoves(PiecePtr piece) {
    std::vector<Move> moves;
    square pos = piece->position;
    square diag;

    // upper left direction
    diag = {pos.first - 1, pos.second - 1};
    while (diag.first >= 0 && diag.second >= 0) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                moves.push_back(Move(capture, pos, diag));
            break;
        }
        // nullptr -> empty square: may be able to move to it
        moves.push_back(Move(position, pos, diag));
        diag.first--;
        diag.second--;
    }

    // upper right direction
    diag = {pos.first - 1, pos.second + 1};
    while (diag.first >= 0 && diag.second <= 7) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                moves.push_back(Move(capture, pos, diag));
            break;
        }
        moves.push_back(Move(position, pos, diag));
        diag.first--;
        diag.second++;
    }

    // lower left direction
    diag = {pos.first + 1, pos.second - 1};
    while (diag.first <= 7 && diag.second >= 0) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                moves.push_back(Move(capture, pos, diag));
            break;
        }
        moves.push_back(Move(position, pos, diag));
        diag.first++;
        diag.second--;
    }

    // lower right direction
    diag = {pos.first + 1, pos.second + 1};
    while (diag.first <= 7 && diag.second <= 7) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                moves.push_back(Move(capture, pos, diag));
            break;
        }
        moves.push_back(Move(position, pos, diag));
        diag.first++;
        diag.second++;
    }

    return moves;
}
std::vector<Move> ChessBoard::getRookMoves(PiecePtr piece) {
    std::vector<Move> moves;
    square pos = piece->position;
    square card;

    // up
    card = {pos.first - 1, pos.second};
    while (card.first >= 0) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                moves.push_back(Move(capture, pos, card));
            break;
        }
        moves.push_back(Move(position, pos, card));
        card.first--;
    }

    // down
    card = {pos.first + 1, pos.second};
    while (card.first <= 7) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                moves.push_back(Move(capture, pos, card));
            break;
        }
        moves.push_back(Move(position, pos, card));
        card.first++;
    }

    // left
    card = {pos.first, pos.second - 1};
    while (card.second >= 0) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                moves.push_back(Move(capture, pos, card));
            break;
        }
        moves.push_back(Move(position, pos, card));
        card.second--;
    }

    // right
    card = {pos.first, pos.second + 1};
    while (card.second <= 7) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                moves.push_back(Move(capture, pos, card));
            break;
        }
        moves.push_back(Move(position, pos, card));
        card.second++;
    }

    return moves;
}
std::vector<Move> ChessBoard::getQueenMoves(PiecePtr piece) {
    std::vector<Move> moves;
    square pos = piece->position;
    square dir;

    // up
    dir = {pos.first - 1, pos.second};
    while (dir.first >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.first--;
    }

    // down
    dir = {pos.first + 1, pos.second};
    while (dir.first <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.first++;
    }

    // left
    dir = {pos.first, pos.second - 1};
    while (dir.second >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.second--;
    }
    
    // right
    dir = {pos.first, pos.second + 1};
    while (dir.second <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.second++;
    }

    // upper left direction
    dir = {pos.first - 1, pos.second - 1};
    while (dir.first >= 0 && dir.second >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        // nullptr -> empty square: may be able to move to it
        moves.push_back(Move(position, pos, dir));
        dir.first--;
        dir.second--;
    }

    // upper right direction
    dir = {pos.first - 1, pos.second + 1};
    while (dir.first >= 0 && dir.second <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.first--;
        dir.second++;
    }

    // lower left direction
    dir = {pos.first + 1, pos.second - 1};
    while (dir.first <= 7 && dir.second >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.first++;
        dir.second--;
    }

    // lower right direction
    dir = {pos.first + 1, pos.second + 1};
    while (dir.first <= 7 && dir.second <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                moves.push_back(Move(capture, pos, dir));
            break;
        }
        moves.push_back(Move(position, pos, dir));
        dir.first++;
        dir.second++;
    }

    return moves;
}
std::vector<Move> ChessBoard::getKingMoves(PiecePtr piece) {
    std::vector<Move> moves;
    square pos = piece->position;

    // upper three squares
    if (pos.first - 1 >= 0) {
        // up
        if (board[pos.first - 1][pos.second] == nullptr) {
            moves.push_back(Move(position, pos, {pos.first - 1, pos.second}));
        }
        else if (board[pos.first - 1][pos.second]->color != piece->color) {
            moves.push_back(Move(capture, pos, {pos.first - 1, pos.second}));
        }

        // upper left
        if (pos.second - 1 >= 0) {
            if (board[pos.first - 1][pos.second - 1] == nullptr) {
                moves.push_back(Move(position, pos, {pos.first - 1, pos.second - 1}));
            }
            else if (board[pos.first - 1][pos.second - 1]->color != piece->color) {
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second - 1}));
            }
        }

        // upper right
        if (pos.second + 1 <= 7) {
            if (board[pos.first - 1][pos.second + 1] == nullptr) {
                moves.push_back(Move(position, pos, {pos.first - 1, pos.second + 1}));
            }
            else if (board[pos.first - 1][pos.second + 1]->color != piece->color) {
                moves.push_back(Move(capture, pos, {pos.first - 1, pos.second + 1}));
            }
        }
    }

    // lower three squares
    if (pos.first + 1 <= 7) {
        // down
        if (board[pos.first + 1][pos.second] == nullptr) {
            moves.push_back(Move(position, pos, {pos.first + 1, pos.second}));
        }
        else if (board[pos.first + 1][pos.second]->color != piece->color) {
            moves.push_back(Move(capture, pos, {pos.first + 1, pos.second}));
        }

        // lower left
        if (pos.second - 1 >= 0) {
            if (board[pos.first + 1][pos.second - 1] == nullptr) {
                moves.push_back(Move(position, pos, {pos.first + 1, pos.second - 1}));
            }
            else if (board[pos.first + 1][pos.second - 1]->color != piece->color) {
                moves.push_back(Move(capture, pos, {pos.first + 1, pos.second - 1}));
            }
        }

        // lower right
        if (pos.second + 1 <= 7) {
            if (board[pos.first + 1][pos.second + 1] == nullptr) {
                moves.push_back(Move(position, pos, {pos.first + 1, pos.second + 1}));
            }
            else if (board[pos.first + 1][pos.second + 1]->color != piece->color) {
                moves.push_back(Move(capture, pos, {pos.first + 1, pos.second + 1}));
            }
        }
    }

    // left square
    if (pos.second - 1 >= 0) {
        if (board[pos.first][pos.second - 1] == nullptr) {
            moves.push_back(Move(position, pos, {pos.first, pos.second - 1}));
        }
        else if (board[pos.first][pos.second - 1]->color != piece->color) {
            moves.push_back(Move(capture, pos, {pos.first, pos.second - 1}));
        }
    }

    // right square
    if (pos.second + 1 <= 7) {
        if (board[pos.first][pos.second + 1] == nullptr) {
            moves.push_back(Move(position, pos, {pos.first, pos.second + 1}));
        }
        else if (board[pos.first][pos.second + 1]->color != piece->color) {
            moves.push_back(Move(capture, pos, {pos.first, pos.second + 1}));
        }
    }

    // castling moves
    switch (piece->color) {
        case white:
            if (whiteKingsideCastleAllowed() == true)  // kingside castle
                moves.push_back(Move(kingsideCastle, pos, {7, 6}));
            if (whiteQueensideCastleAllowed() == true)
                moves.push_back(Move(queensideCastle, pos, {7, 2}));
            break;
        case black:
            if (blackKingsideCastleAllowed() == true)
                moves.push_back(Move(kingsideCastle, pos, {0, 6}));
            if (blackQueensideCastleAllowed() == true)
                moves.push_back(Move(queensideCastle, pos, {0, 2}));
            break;
    }


    return moves;
}

// more helper methods
bool ChessBoard::enPassantAllowed(PiecePtr piece) {
    if (enPassantWindow != nullptr && enPassantWindow->color != piece->color) {
        square epPos = enPassantWindow->position;
        if (piece->position == square{epPos.first, epPos.second - 1} || piece->position == square{epPos.first, epPos.second + 1})
            return true;
    }
    return false;
}
bool ChessBoard::whiteKingsideCastleAllowed() {
    std::shared_ptr<King> kingPtr = std::dynamic_pointer_cast<King>(whiteKing);
    std::shared_ptr<Rook> rookPtr = std::dynamic_pointer_cast<Rook>(board[7][7]);
    if (kingPtr->hasMoved == true)
        return false;
    else if (rookPtr == nullptr || rookPtr->hasMoved == true)
        return false;
    else if (board[7][5] != nullptr || board[7][6] != nullptr)
        return false;
    
    std::vector<square> attackSquares = getAttackSquares(black);
    for (square s : attackSquares) {
        if (s == square{7, 4} || s == square{7, 5} || s == square{7, 6})
            return false;
    }

    return true;
}
bool ChessBoard::blackKingsideCastleAllowed() {
    std::shared_ptr<King> kingPtr = std::dynamic_pointer_cast<King>(blackKing);
    std::shared_ptr<Rook> rookPtr = std::dynamic_pointer_cast<Rook>(board[0][7]);
    if (kingPtr->hasMoved == true)
        return false;
    else if (rookPtr == nullptr || rookPtr->hasMoved == true)
        return false;
    else if (board[0][5] != nullptr || board[0][6] != nullptr)
        return false;
    
    std::vector<square> attackSquares = getAttackSquares(white);
    for (square s : attackSquares) {
        if (s == square{0, 4} || s == square{0, 5} || s == square{0, 6})
            return false;
    }

    return true;
}
bool ChessBoard::whiteQueensideCastleAllowed() {
    std::shared_ptr<King> kingPtr = std::dynamic_pointer_cast<King>(whiteKing);
    std::shared_ptr<Rook> rookPtr = std::dynamic_pointer_cast<Rook>(board[7][0]);
    if (kingPtr->hasMoved == true)
        return false;
    else if (rookPtr == nullptr || rookPtr->hasMoved == true)
        return false;
    else if (board[7][1] != nullptr || board[7][2] != nullptr || board[7][3] != nullptr)
        return false;
    
    std::vector<square> attackSquares = getAttackSquares(black);
    for (square s : attackSquares) {
        if (s == square{7, 4} || s == square{7, 3} || s == square{7, 2})
            return false;
    }

    return true;
}
bool ChessBoard::blackQueensideCastleAllowed() {
    std::shared_ptr<King> kingPtr = std::dynamic_pointer_cast<King>(blackKing);
    std::shared_ptr<Rook> rookPtr = std::dynamic_pointer_cast<Rook>(board[0][0]);
    if (kingPtr->hasMoved == true)
        return false;
    else if (rookPtr == nullptr || rookPtr->hasMoved == true)
        return false;
    else if (board[0][1] != nullptr || board[0][2] != nullptr || board[0][3] != nullptr)
        return false;
    
    std::vector<square> attackSquares = getAttackSquares(white);
    for (square s : attackSquares) {
        if (s == square{0, 4} || s == square{0, 3} || s == square{0, 2})
            return false;
    }

    return true;
}


std::vector<square> ChessBoard::getAttackSquares(playerColor color) {
    std::vector<square> attackedSquares;
    switch (color) {
        case white:
            for (PiecePtr piece : whitePieces) {
                std::vector<square> attacks;
                switch (piece->type) {
                    case pawn:
                        attacks = pawnAttackSquares(piece);
                        break;
                    case knight:
                        attacks = knightAttackSquares(piece);
                        break;
                    case bishop:
                        attacks = bishopAttackSquares(piece);
                        break;
                    case rook:
                        attacks = rookAttackSquares(piece);
                        break;
                    case queen:
                        attacks = queenAttackSquares(piece);
                        break;
                    case king:
                        attacks = kingAttackSquares(piece);
                        break;
                }
                attackedSquares.insert(attackedSquares.end(), attacks.begin(), attacks.end());
            }
            break;
        case black:
            for (PiecePtr piece : blackPieces) {
                std::vector<square> attacks;
                switch (piece->type) {
                    case pawn:
                        attacks = pawnAttackSquares(piece);
                        break;
                    case knight:
                        attacks = knightAttackSquares(piece);
                        break;
                    case bishop:
                        attacks = bishopAttackSquares(piece);
                        break;
                    case rook:
                        attacks = rookAttackSquares(piece);
                        break;
                    case queen:
                        attacks = queenAttackSquares(piece);
                        break;
                    case king:
                        attacks = kingAttackSquares(piece);
                        break;
                }
                attackedSquares.insert(attackedSquares.end(), attacks.begin(), attacks.end());
            }
            break;
    }
    return attackedSquares;
}
// getAttackSquares() helper methods
std::vector<square> ChessBoard::pawnAttackSquares(PiecePtr piece) {
    std::vector<square> attackedSquares;
    square pos = piece->position;

    if (pos.second - 1 >= 0) {  // left diagonal
        PiecePtr leftDiagonal;
        switch (piece->color) {
            case white:  // white moves up
                leftDiagonal = board[pos.first - 1][pos.second - 1];  // upperLeft
                if (leftDiagonal == nullptr || leftDiagonal->color == black)
                    attackedSquares.push_back({pos.first - 1, pos.second - 1});
                break;
            case black:  // black moves down
                leftDiagonal = board[pos.first + 1][pos.second - 1];  // lowerLeft
                if (leftDiagonal == nullptr || leftDiagonal->color == white)
                    attackedSquares.push_back({pos.first + 1, pos.second - 1});
                break;
        }
    }
    if (pos.second + 1 <= 7) {  // right diagonal
        PiecePtr rightDiagonal;
        switch (piece->color) {
            case white:
                rightDiagonal = board[pos.first - 1][pos.second + 1];  // upperRight
                if (rightDiagonal == nullptr || rightDiagonal->color == black)
                    attackedSquares.push_back({pos.first - 1, pos.second + 1});
                break;
            case black:  // black moves down
                rightDiagonal = board[pos.first + 1][pos.second + 1];  // lowerRight
                if (rightDiagonal == nullptr || rightDiagonal->color == white)
                    attackedSquares.push_back({pos.first + 1, pos.second + 1});
                break;
        }
    }
    
    return attackedSquares;
}
std::vector<square> ChessBoard::knightAttackSquares(PiecePtr piece) {
    std::vector<square> attackedSquares;
    square pos = piece->position;

    if (pos.first - 2 >= 0) {  // two rows up, one col left/right
        if (pos.second - 1 >= 0) {
            PiecePtr p = board[pos.first - 2][pos.second - 1];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first - 2, pos.second - 1});
        }
        if (pos.second + 1 <= 7) {
            PiecePtr p = board[pos.first - 2][pos.second + 1];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first - 2, pos.second + 1});
        }
    }
    if (pos.first - 1 >= 0) {  // one row up, two col left/right
        if (pos.second - 2 >= 0) {
            PiecePtr p = board[pos.first - 1][pos.second - 2];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first - 1, pos.second - 2});
        }
        if (pos.second + 2 <= 7) {
            PiecePtr p = board[pos.first - 1][pos.second + 2];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first - 1, pos.second + 2});
        }
    }
    if (pos.first + 1 <= 7) {  // one row down, two col left/right
        if (pos.second - 2 >= 0) {
            PiecePtr p = board[pos.first + 1][pos.second - 2];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first + 1, pos.second - 2});
        }
        if (pos.second + 2 <= 7) {
            PiecePtr p = board[pos.first + 1][pos.second + 2];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first + 1, pos.second + 2});
        }
    }
    if (pos.first + 2 <= 7) {  // two rows down, one col left/right
        if (pos.second - 1 >= 0) {
            PiecePtr p = board[pos.first + 2][pos.second - 1];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first + 2, pos.second - 1});
        }
        if (pos.second + 1 <= 7) {
            PiecePtr p = board[pos.first + 2][pos.second + 1];
            if (p == nullptr || p->color != piece->color)
                attackedSquares.push_back({pos.first + 2, pos.second + 1});
        }
    }
    return attackedSquares;
}
std::vector<square> ChessBoard::bishopAttackSquares(PiecePtr piece) {
    std::vector<square> attackedSquares;
    square pos = piece->position;

    // check diagonal squares to see if an opponent piece is targeted
    square diag;

    // upper left
    diag = {pos.first - 1, pos.second - 1};
    while (diag.first >= 0 && diag.second >= 0) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                attackedSquares.push_back({diag.first, diag.second});
            break;
        }
        attackedSquares.push_back({diag.first, diag.second});
        diag.first--;
        diag.second--;
    }

    // upper right
    diag = {pos.first - 1, pos.second + 1};
    while (diag.first >= 0 && diag.second <= 7) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                attackedSquares.push_back({diag.first, diag.second});
            break;
        }
        attackedSquares.push_back({diag.first, diag.second});
        diag.first--;
        diag.second++;
    }

    // lower left
    diag = {pos.first + 1, pos.second - 1};
    while (diag.first <= 7 && diag.second >= 0) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                attackedSquares.push_back({diag.first, diag.second});
            break;
        }
        attackedSquares.push_back({diag.first, diag.second});
        diag.first++;
        diag.second--;
    }

    // lower right
    diag = {pos.first + 1, pos.second + 1};
    while (diag.first <= 7 && diag.second <= 7) {
        if (board[diag.first][diag.second] != nullptr) {
            if (board[diag.first][diag.second]->color != piece->color)
                attackedSquares.push_back({diag.first, diag.second});
            break;
        }
        attackedSquares.push_back({diag.first, diag.second});
        diag.first++;
        diag.second++;
    }

    return attackedSquares;
}
std::vector<square> ChessBoard::rookAttackSquares(PiecePtr piece) {
    std::vector<square> attackedSquares;
    square pos = piece->position;

    // check cardinal squares to see if an opponent piece is targeted
    square card;

    // up (north)
    card = {pos.first - 1, pos.second};
    while (card.first >= 0) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                attackedSquares.push_back({card.first, card.second});
            break;
        }
        attackedSquares.push_back({card.first, card.second});
        card.first--;
    }

    // down (south)
    card = {pos.first + 1, pos.second};
    while (card.first <= 7) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                attackedSquares.push_back({card.first, card.second});
            break;
        }
        attackedSquares.push_back({card.first, card.second});
        card.first++;
    }

    // left
    card = {pos.first, pos.second - 1};
    while (card.second >= 0) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                attackedSquares.push_back({card.first, card.second});
            break;
        }
        attackedSquares.push_back({card.first, card.second});
        card.second--;
    }

    // right
    card = {pos.first, pos.second + 1};
    while (card.second <= 7) {
        if (board[card.first][card.second] != nullptr) {
            if (board[card.first][card.second]->color != piece->color)
                attackedSquares.push_back({card.first, card.second});
            break;
        }
        attackedSquares.push_back({card.first, card.second});
        card.second++;
    }

    return attackedSquares;
}
std::vector<square> ChessBoard::queenAttackSquares(PiecePtr piece) {
    std::vector<square> attackedSquares;
    square pos = piece->position;

    // check all directions (cardinal and diagonal) for opponent pieces
    square dir;

    // up (north)
    dir = {pos.first - 1, pos.second};
    while (dir.first >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.first--;
    }

    // down (south)
    dir = {pos.first + 1, pos.second};
    while (dir.first <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.first++;
    }

    // left
    dir = {pos.first, pos.second - 1};
    while (dir.second >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.second--;
    }

    // right
    dir = {pos.first, pos.second + 1};
    while (dir.second <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.second++;
    }

    // upper left
    dir = {pos.first - 1, pos.second - 1};
    while (dir.first >= 0 && dir.second >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.first--;
        dir.second--;
    }

    // upper right
    dir = {pos.first - 1, pos.second + 1};
    while (dir.first >= 0 && dir.second <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.first--;
        dir.second++;
    }

    // lower left
    dir = {pos.first + 1, pos.second - 1};
    while (dir.first <= 7 && dir.second >= 0) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.first++;
        dir.second--;
    }

    // lower right
    dir = {pos.first + 1, pos.second + 1};
    while (dir.first <= 7 && dir.second <= 7) {
        if (board[dir.first][dir.second] != nullptr) {
            if (board[dir.first][dir.second]->color != piece->color)
                attackedSquares.push_back({dir.first, dir.second});
            break;
        }
        attackedSquares.push_back({dir.first, dir.second});
        dir.first++;
        dir.second++;
    }


    return attackedSquares;
}
std::vector<square> ChessBoard::kingAttackSquares(PiecePtr piece) {
    std::vector<square> attackedSquares;
    square pos = piece->position;

    // check all directions for opponent pieces
    if (pos.first - 1 >= 0 &&
        (board[pos.first - 1][pos.second] == nullptr ||
         board[pos.first - 1][pos.second]->color != piece->color)) {  // up
            attackedSquares.push_back({pos.first - 1, pos.second});
    }

    if (pos.first + 1 <= 7 &&
        (board[pos.first + 1][pos.second] == nullptr ||
         board[pos.first + 1][pos.second]->color != piece->color)) {  // down
            attackedSquares.push_back({pos.first + 1, pos.second});
    }

    if (pos.second - 1 >= 0 &&
        (board[pos.first][pos.second - 1] == nullptr ||
         board[pos.first][pos.second - 1]->color != piece->color)) {  // left
            attackedSquares.push_back({pos.first, pos.second - 1});
    }

    if (pos.second + 1 <= 7 &&
        (board[pos.first][pos.second + 1] == nullptr ||
         board[pos.first][pos.second + 1]->color != piece->color)) {  // right
            attackedSquares.push_back({pos.first, pos.second + 1});
    }

    if (pos.first - 1 >= 0 && pos.second - 1 >= 0 &&
        (board[pos.first - 1][pos.second - 1] == nullptr ||
         board[pos.first - 1][pos.second - 1]->color != piece->color)) {  // upper left
            attackedSquares.push_back({pos.first - 1, pos.second - 1});
    }

    if (pos.first - 1 >= 0 && pos.second + 1 <= 7 &&
        (board[pos.first - 1][pos.second + 1] == nullptr ||
         board[pos.first - 1][pos.second + 1]->color != piece->color)) {  // upper right
            attackedSquares.push_back({pos.first - 1, pos.second + 1});
    }

    if (pos.first + 1 <= 7 && pos.second - 1 >= 0 &&
        (board[pos.first + 1][pos.second - 1] == nullptr ||
         board[pos.first + 1][pos.second - 1]->color != piece->color)) {  // lower right
            attackedSquares.push_back({pos.first + 1, pos.second - 1});
    }

    if (pos.first + 1 <= 7 && pos.second + 1 <= 7 &&
        (board[pos.first + 1][pos.second + 1] == nullptr ||
         board[pos.first + 1][pos.second + 1]->color != piece->color)) {  // lower right
            attackedSquares.push_back({pos.first + 1, pos.second + 1});
    }

    return attackedSquares;
}


bool ChessBoard::isInCheck(playerColor color) {
    square kingPos;
    switch (color) {
        case white:
            kingPos = whiteKing->position;
            for (square s : getAttackSquares(black)) {
                if (kingPos == s)
                    return true;
            }
            break;
        case black:
            kingPos = blackKing->position;
            for (square s : getAttackSquares(white)) {
                if (kingPos == s)
                    return true;
            }
            break;
    }
    return false;
}


std::ostream& operator<<(std::ostream& os, ChessBoard& cb) {
    for (int row = 0; row < 8; row++) {
        os << "+---+---+---+---+---+---+---+---+" << std::endl;
        for (int col = 0; col < 8; col++) {
            std::shared_ptr<Piece> piece = cb.board[row][col];
            if (piece == nullptr)
                os << "|   ";
            else
                os << "| " << piece << " ";
        }
        std::cout << "|" << std::endl;
    }
    std::cout << "+---+---+---+---+---+---+---+---+" << std::endl;
    return os;
}