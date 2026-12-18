#ifndef KM_TYPES_H
#define KM_TYPES_H

/*
 * knightmind/types.h - Core shared types for Knight Mind (include as <knightmind/types.h>).
 * OWNER: Chief Architect. Changes require an `interface` PR.
 * Included by every module. Must stay free of function definitions
 * other than tiny static inline helpers.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* ------------------------------------------------------------------ */
/* Limits                                                             */
/* ------------------------------------------------------------------ */
#define KM_ENGINE_NAME     "Knight Mind"
#define KM_ENGINE_VERSION  "0.1.0"

#define MAX_MOVES          256     /* upper bound for any legal position   */
#define MAX_PLY            128     /* maximum search depth from the root   */
#define MAX_GAME_PLY       1024    /* maximum plies kept in undo history   */

/* ------------------------------------------------------------------ */
/* Primitive types                                                    */
/* ------------------------------------------------------------------ */
typedef uint64_t Bitboard;
typedef uint64_t Key;
typedef int32_t  Score;            /* centipawns, side-to-move relative     */

/* ------------------------------------------------------------------ */
/* Colors, pieces                                                     */
/* ------------------------------------------------------------------ */
typedef enum { WHITE = 0, BLACK = 1, COLOR_NB = 2 } Color;

typedef enum {
    PT_NONE = 0,
    PT_PAWN, PT_KNIGHT, PT_BISHOP, PT_ROOK, PT_QUEEN, PT_KING,
    PIECE_TYPE_NB = 7
} PieceType;

/* Piece = (color << 3) | type. PIECE_NONE == 0. */
typedef enum {
    PIECE_NONE = 0,
    W_PAWN = 1, W_KNIGHT, W_BISHOP, W_ROOK, W_QUEEN, W_KING,
    B_PAWN = 9, B_KNIGHT, B_BISHOP, B_ROOK, B_QUEEN, B_KING,
    PIECE_NB = 16
} Piece;

static inline Piece     make_piece(Color c, PieceType t) { return (Piece)((c << 3) | t); }
static inline Color     piece_color(Piece p)             { return (Color)(p >> 3); }
static inline PieceType piece_type(Piece p)              { return (PieceType)(p & 7); }
static inline Color     color_flip(Color c)              { return (Color)(c ^ 1); }

/* ------------------------------------------------------------------ */
/* Squares, files, ranks  (little-endian rank-file: A1 = 0, H8 = 63)  */
/* ------------------------------------------------------------------ */
typedef enum {
    SQ_A1, SQ_B1, SQ_C1, SQ_D1, SQ_E1, SQ_F1, SQ_G1, SQ_H1,
    SQ_A2, SQ_B2, SQ_C2, SQ_D2, SQ_E2, SQ_F2, SQ_G2, SQ_H2,
    SQ_A3, SQ_B3, SQ_C3, SQ_D3, SQ_E3, SQ_F3, SQ_G3, SQ_H3,
    SQ_A4, SQ_B4, SQ_C4, SQ_D4, SQ_E4, SQ_F4, SQ_G4, SQ_H4,
    SQ_A5, SQ_B5, SQ_C5, SQ_D5, SQ_E5, SQ_F5, SQ_G5, SQ_H5,
    SQ_A6, SQ_B6, SQ_C6, SQ_D6, SQ_E6, SQ_F6, SQ_G6, SQ_H6,
    SQ_A7, SQ_B7, SQ_C7, SQ_D7, SQ_E7, SQ_F7, SQ_G7, SQ_H7,
    SQ_A8, SQ_B8, SQ_C8, SQ_D8, SQ_E8, SQ_F8, SQ_G8, SQ_H8,
    SQ_NONE = 64,
    SQUARE_NB = 64
} Square;

typedef enum { FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H, FILE_NB } File;
typedef enum { RANK_1, RANK_2, RANK_3, RANK_4, RANK_5, RANK_6, RANK_7, RANK_8, RANK_NB } Rank;

static inline File   file_of(Square s)           { return (File)(s & 7); }
static inline Rank   rank_of(Square s)           { return (Rank)(s >> 3); }
static inline Square make_square(File f, Rank r) { return (Square)((r << 3) | f); }
static inline bool   square_is_ok(Square s)      { return (unsigned)s < SQUARE_NB; }

/* Pawn push direction (in square-index units) */
static inline int pawn_push(Color c) { return c == WHITE ? 8 : -8; }

/* ------------------------------------------------------------------ */
/* Castling rights (bitmask)                                          */
/* ------------------------------------------------------------------ */
typedef enum {
    CASTLE_NONE = 0,
    CASTLE_WK = 1, CASTLE_WQ = 2, CASTLE_BK = 4, CASTLE_BQ = 8,
    CASTLE_ALL = 15
} CastlingRights;

/* ------------------------------------------------------------------ */
/* Moves                                                              */
/* 16-bit: bits 0-5 to, 6-11 from, 12-15 flags                        */
/* Flag bit 2 (value 4) = capture, bit 3 (value 8) = promotion.       */
/* ------------------------------------------------------------------ */
typedef uint16_t Move;

typedef enum {
    MF_QUIET        = 0,
    MF_DOUBLE_PUSH  = 1,
    MF_KING_CASTLE  = 2,
    MF_QUEEN_CASTLE = 3,
    MF_CAPTURE      = 4,
    MF_EP_CAPTURE   = 5,
    /* 6, 7 unused */
    MF_PROMO_N      = 8,
    MF_PROMO_B      = 9,
    MF_PROMO_R      = 10,
    MF_PROMO_Q      = 11,
    MF_PROMO_CAP_N  = 12,
    MF_PROMO_CAP_B  = 13,
    MF_PROMO_CAP_R  = 14,
    MF_PROMO_CAP_Q  = 15
} MoveFlag;

#define MOVE_NONE  ((Move)0)
#define MOVE_NULL  ((Move)0xFFFF)   /* used only inside search for null move */

static inline Move   move_make(Square from, Square to, MoveFlag f)
                                                  { return (Move)(to | (from << 6) | (f << 12)); }
static inline Square move_to(Move m)              { return (Square)(m & 0x3F); }
static inline Square move_from(Move m)            { return (Square)((m >> 6) & 0x3F); }
static inline MoveFlag move_flags(Move m)         { return (MoveFlag)(m >> 12); }
static inline bool   move_is_capture(Move m)      { return (m >> 12) & 4; }   /* incl. ep, promo-cap */
static inline bool   move_is_promotion(Move m)    { return (m >> 12) & 8; }
static inline bool   move_is_castle(Move m)       { unsigned f = m >> 12; return f == 2 || f == 3; }
static inline bool   move_is_ep(Move m)           { return (m >> 12) == MF_EP_CAPTURE; }
static inline bool   move_is_quiet(Move m)        { return !move_is_capture(m) && !move_is_promotion(m); }
/* Valid only if move_is_promotion(m) */
static inline PieceType move_promo_type(Move m)   { return (PieceType)(PT_KNIGHT + ((m >> 12) & 3)); }

typedef struct {
    Move  moves[MAX_MOVES];
    int   scores[MAX_MOVES];     /* ordering scores, filled by search/ordering */
    int   count;
} MoveList;

/* ------------------------------------------------------------------ */
/* Position                                                           */
/* ------------------------------------------------------------------ */

/* State needed to undo one move. Stored in Position.history[]. */
typedef struct {
    Move     move;
    Piece    captured;           /* PIECE_NONE if none (ep: the captured pawn)  */
    uint8_t  castling;           /* rights BEFORE the move                      */
    Square   ep_square;          /* ep square BEFORE the move (or SQ_NONE)      */
    uint8_t  halfmove_clock;     /* BEFORE the move                             */
    Key      key;                /* Zobrist key BEFORE the move                 */
} Undo;

typedef struct {
    /* Piece placement */
    Bitboard by_type[PIECE_TYPE_NB];   /* index PT_NONE (0) unused           */
    Bitboard by_color[COLOR_NB];
    Bitboard occupied;                 /* by_color[WHITE] | by_color[BLACK]  */
    Piece    board[SQUARE_NB];         /* mailbox mirror of the bitboards    */
    Square   king_sq[COLOR_NB];

    /* Game state */
    Color    side_to_move;
    uint8_t  castling;                 /* CastlingRights mask                */
    Square   ep_square;                /* SQ_NONE if no ep target            */
    uint8_t  halfmove_clock;           /* plies since pawn move / capture    */
    uint16_t fullmove_number;          /* starts at 1, ++ after Black moves  */

    /* Hashing */
    Key      key;                      /* full Zobrist key                   */

    /* History (for unmake and repetition detection) */
    int      history_ply;              /* number of valid entries in history */
    Undo     history[MAX_GAME_PLY];
} Position;

/* Convenience accessors (read-only) */
static inline Bitboard pos_pieces(const Position *p, Color c, PieceType t)
                                                  { return p->by_type[t] & p->by_color[c]; }
static inline Piece    pos_piece_on(const Position *p, Square s) { return p->board[s]; }

/* ------------------------------------------------------------------ */
/* Scores                                                             */
/* ------------------------------------------------------------------ */
#define SCORE_ZERO        0
#define SCORE_DRAW        0
#define SCORE_MATE        32000
#define SCORE_INFINITE    32001
#define SCORE_NONE        32002
#define SCORE_MATE_IN_MAX (SCORE_MATE - MAX_PLY)

static inline Score mate_in(int ply)  { return SCORE_MATE - ply; }
static inline Score mated_in(int ply) { return -SCORE_MATE + ply; }
static inline bool  score_is_mate(Score s) { return s >= SCORE_MATE_IN_MAX || s <= -SCORE_MATE_IN_MAX; }

/* ------------------------------------------------------------------ */
/* Compile-time sanity checks                                         */
/* ------------------------------------------------------------------ */
_Static_assert(sizeof(Move) == 2,      "Move must be 16 bits");
_Static_assert(sizeof(Bitboard) == 8,  "Bitboard must be 64 bits");
_Static_assert(SQUARE_NB == 64,        "board must have 64 squares");

#endif /* KM_TYPES_H */
