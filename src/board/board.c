
#include <knightmind/board.h>

static const char *const SQUARE_NAMES[SQUARE_NB] = {
    "a1","b1","c1","d1","e1","f1","g1","h1",
    "a2","b2","c2","d2","e2","f2","g2","h2",
    "a3","b3","c3","d3","e3","f3","g3","h3",
    "a4","b4","c4","d4","e4","f4","g4","h4",
    "a5","b5","c5","d5","e5","f5","g5","h5",
    "a6","b6","c6","d6","e6","f6","g6","h6",
    "a7","b7","c7","d7","e7","f7","g7","h7",
    "a8","b8","c8","d8","e8","f8","g8","h8"
};

/* Indexed by Piece: 0 none, 1-6 white PNBRQK, 7-8 unused, 9-14 black pnbrqk, 15 unused */
static const char PIECE_CHARS[PIECE_NB + 1] = " PNBRQK  pnbrqk ";

const char *square_to_string(Square s)
{
    return is_square(s) ? SQUARE_NAMES[s] : "-";
}

Square square_from_string(const char *str)
{
    if (!str) return SQ_NONE;
    char f = str[0], r = str[1];
    if (f < 'a' || f > 'h' || r < '1' || r > '8') return SQ_NONE;
    return make_file((File)(f - 'a'), (Rank)(r - '1'));
}

char piece_to_char(Piece p)
{
    return ((unsigned)p < PIECE_NB) ? PIECE_CHARS[p] : ' ';
}

Piece piece_from_char(char c)
{
    if (c == ' ') return PIECE_NONE;
    for (int i = W_PAWN; i <= B_KING; i++)
        if (PIECE_CHARS[i] == c) return (Piece)i;
    return PIECE_NONE;
}
