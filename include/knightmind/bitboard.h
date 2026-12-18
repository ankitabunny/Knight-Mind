#ifndef KM_BITBOARD_H
#define KM_BITBOARD_H

/*
 * knightmind/bitboard.h - Bitboard constants and bit-manipulation primitives.
 * MODULE: board (foundation)   OWNER: Member 1
 * Depends on: types.h only.
 * Thread-safety: all functions are pure; safe from any thread.
 */

#include <knightmind/types.h>

/* ------------------------------------------------------------------ */
/* Constants                                                          */
/* ------------------------------------------------------------------ */
#define BB_EMPTY     ((Bitboard)0)
#define BB_ALL       (~(Bitboard)0)

#define BB_FILE_A    ((Bitboard)0x0101010101010101ULL)
#define BB_FILE_B    (BB_FILE_A << 1)
#define BB_FILE_C    (BB_FILE_A << 2)
#define BB_FILE_D    (BB_FILE_A << 3)
#define BB_FILE_E    (BB_FILE_A << 4)
#define BB_FILE_F    (BB_FILE_A << 5)
#define BB_FILE_G    (BB_FILE_A << 6)
#define BB_FILE_H    (BB_FILE_A << 7)

#define BB_RANK_1    ((Bitboard)0x00000000000000FFULL)
#define BB_RANK_2    (BB_RANK_1 << 8)
#define BB_RANK_3    (BB_RANK_1 << 16)
#define BB_RANK_4    (BB_RANK_1 << 24)
#define BB_RANK_5    (BB_RANK_1 << 32)
#define BB_RANK_6    (BB_RANK_1 << 40)
#define BB_RANK_7    (BB_RANK_1 << 48)
#define BB_RANK_8    (BB_RANK_1 << 56)

#define BB_LIGHT_SQUARES ((Bitboard)0x55AA55AA55AA55AAULL)
#define BB_DARK_SQUARES  ((Bitboard)0xAA55AA55AA55AA55ULL)

/* ------------------------------------------------------------------ */
/* Square / file / rank masks                                         */
/* ------------------------------------------------------------------ */
static inline Bitboard bb_square(Square s) { return (Bitboard)1 << s; }
static inline Bitboard bb_file(File f)     { return BB_FILE_A << f; }
static inline Bitboard bb_rank(Rank r)     { return BB_RANK_1 << (8 * r); }

/* ------------------------------------------------------------------ */
/* Bit counting and scanning                                          */
/* Precondition for bb_lsb / bb_msb / bb_pop_lsb: b != 0.             */
/* ------------------------------------------------------------------ */
#if defined(__GNUC__) || defined(__clang__)
static inline int    bb_popcount(Bitboard b) { return __builtin_popcountll(b); }
static inline Square bb_lsb(Bitboard b)      { return (Square)__builtin_ctzll(b); }
static inline Square bb_msb(Bitboard b)      { return (Square)(63 ^ __builtin_clzll(b)); }
#else
int    bb_popcount(Bitboard b);   /* portable fallbacks implemented in board/bitboard.c */
Square bb_lsb(Bitboard b);
Square bb_msb(Bitboard b);
#endif

/* Returns the least-significant set square and clears it from *b. */
static inline Square bb_pop_lsb(Bitboard *b)
{
    Square s = bb_lsb(*b);
    *b &= *b - 1;
    return s;
}

static inline bool bb_is_empty(Bitboard b)       { return b == 0; }
static inline bool bb_more_than_one(Bitboard b)  { return (b & (b - 1)) != 0; }
static inline bool bb_test(Bitboard b, Square s) { return (b >> s) & 1; }
static inline Bitboard bb_set(Bitboard b, Square s)   { return b | bb_square(s); }
static inline Bitboard bb_clear(Bitboard b, Square s) { return b & ~bb_square(s); }

/* ------------------------------------------------------------------ */
/* Directional shifts (edge-safe: bits never wrap across files)       */
/* ------------------------------------------------------------------ */
static inline Bitboard bb_north(Bitboard b)     { return b << 8; }
static inline Bitboard bb_south(Bitboard b)     { return b >> 8; }
static inline Bitboard bb_east(Bitboard b)      { return (b & ~BB_FILE_H) << 1; }
static inline Bitboard bb_west(Bitboard b)      { return (b & ~BB_FILE_A) >> 1; }
static inline Bitboard bb_north_east(Bitboard b){ return (b & ~BB_FILE_H) << 9; }
static inline Bitboard bb_north_west(Bitboard b){ return (b & ~BB_FILE_A) << 7; }
static inline Bitboard bb_south_east(Bitboard b){ return (b & ~BB_FILE_H) >> 7; }
static inline Bitboard bb_south_west(Bitboard b){ return (b & ~BB_FILE_A) >> 9; }

/* Pawn pushes / captures for a whole set of pawns, from the mover's view. */
static inline Bitboard bb_pawn_push(Bitboard pawns, Color c)
{
    return c == WHITE ? bb_north(pawns) : bb_south(pawns);
}
static inline Bitboard bb_pawn_attacks_east(Bitboard pawns, Color c)
{
    return c == WHITE ? bb_north_east(pawns) : bb_south_east(pawns);
}
static inline Bitboard bb_pawn_attacks_west(Bitboard pawns, Color c)
{
    return c == WHITE ? bb_north_west(pawns) : bb_south_west(pawns);
}

/* ------------------------------------------------------------------ */
/* Distance helpers                                                   */
/* ------------------------------------------------------------------ */
static inline int bb_abs(int x) { return x < 0 ? -x : x; }
static inline int sq_file_distance(Square a, Square b) { return bb_abs((int)file_of(a) - (int)file_of(b)); }
static inline int sq_rank_distance(Square a, Square b) { return bb_abs((int)rank_of(a) - (int)rank_of(b)); }
static inline int sq_distance(Square a, Square b)
{
    int df = sq_file_distance(a, b), dr = sq_rank_distance(a, b);
    return df > dr ? df : dr;   /* Chebyshev (king-move) distance */
}

/* ------------------------------------------------------------------ */
/* Debug                                                              */
/* ------------------------------------------------------------------ */

/*
 * bb_to_string - render a bitboard as an 8x8 ASCII diagram (rank 8 on top).
 * @b:      bitboard to render
 * @buf:    output buffer, must hold at least BB_STRING_SIZE bytes
 * Returns buf. Never fails.
 */
#define BB_STRING_SIZE 128
char *bb_to_string(Bitboard b, char buf[BB_STRING_SIZE]);

#endif /* KM_BITBOARD_H */
