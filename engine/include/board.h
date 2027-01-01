#include <iostream>
#include <vector>
#include <cstdint>
#include <map>
#include <string>


//using namespace std;

typedef struct position{
    int x;
    int y;
}position;


class Board{
    private:
        uint8_t board[8][8];
        
        std::vector<position> validMoves = {};
        //required for when a piece is selescted so that it can be deselected detect a move to the currentPos
        //position currentPos;
        //stores {0,0} if no enpassant is valid otherwise it will store the capturable square
        position enPassantPawn = {0,0};
        
        std::string pastMoveCode[2][50];
        int xorBit = 0;
        
        int moveSinceReset = 0;
        uint64_t boardDisplayBits = 0;
        int boardDisplayRow = 0;

        

    public:
        volatile bool gameDraw = 0;
        volatile uint8_t gameResign = 0;
        void set_bits(std::vector<position> squares);
        uint64_t get_layout();
        std::vector<position> get_valid_moves();
        uint8_t get_piece(position pos);
        void add_history();
        void reset_move_tracker();
        using MoveValidator = bool(Board::*)(position,position);
        static constexpr uint8_t movedMask = 0x40;
        static constexpr uint8_t blackMask = 0x80;
        static constexpr uint8_t pieceMask = 0x0F;
        static constexpr uint8_t pawn = 1;
        static constexpr uint8_t knight = 2;
        static constexpr uint8_t bishop = 3;
        static constexpr uint8_t rook = 4;
        static constexpr uint8_t queen = 5;
        static constexpr uint8_t king = 6;
        Board();
        ~Board();
        void display_details();
        void select_piece(position currentPos);
        std::vector<position> valid_moves(position currentPos, MoveValidator funct);
        bool is_valid_pawn_move(position currentPos, position move);
        bool is_valid_knight_move(position currentPos, position move);
        bool is_valid_bishop_move(position currentPos, position move);
        bool is_valid_rook_move(position currentPos, position move);
        bool is_valid_queen_move(position currentPos, position move);
        bool is_valid_king_move(position currentPos, position move);
        void move_piece(position move, position selectedPos);
        bool is_valid_enpassant(position currentPos, position move);
        bool is_valid_castle(position currentPos, position move);
        void promote(position pos, uint8_t chosenPiece);
        void castle(position pos, position move);
        bool is_same_colour(uint8_t piece1, uint8_t piece2);
        bool is_inbounds(position move);
        bool can_capture(position target, uint8_t colour);
        bool is_move_into_check(position currentPos, position move);
        std::map<uint8_t, MoveValidator> pieceMoves = {  {pawn ,&Board::is_valid_pawn_move},
                                                    {knight,&Board::is_valid_knight_move}, 
                                                    {king, &Board::is_valid_king_move},
                                                    {bishop,&Board::is_valid_bishop_move}, 
                                                    {rook, &Board::is_valid_rook_move}, 
                                                    {queen ,&Board::is_valid_queen_move}};
        
        
        
       

        uint8_t turn = 0;
        
        bool is_game_end();

        bool is_fifty_moves();
        bool is_insufficient_material();
        bool is_stalemate(position kingPos);
        bool is_three_repeat();
        bool is_same_board(uint8_t compare[8][8]);


        bool is_checkmate(position kingPos);
        std::string board_encode();
        void display_board();
        void set_display(uint64_t bits);
        
        
    
};

