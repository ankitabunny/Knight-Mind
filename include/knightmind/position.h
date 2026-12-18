
#ifndef KM_POSITION_H
#define KM_POSITION_H

#include <stdio.h>
#include <knightmind/type.h>
#include <knightmind/bitboard.h>

/* Position and Undo structs are defined in type.h. */

#define START_FEN "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

/* ---- Inline helpers (pos_pieces / pos_piece_on are already in type.h) ---- */
static inline bool pos_has_non_pawn_material(const Position *p, Colour c)
{
    return (p->by_colour[c] & ~(p->by_type[PT_PAWN] | p->by_type[PT_KING])) != 0;
}

/* ---- Setup / FEN ---- */
void pos_init_startpos(Position *p);
bool pos_set_fen(Position *p, const char *fen);                      /* false on parse/validation error; p untouched on failure */
void pos_get_fen(const Position *p, char *buf, size_t size);         /* size >= 100 recommended */
bool pos_validate(const Position *p, char *err, size_t err_size);    /* err may be NULL */
void pos_print(const Position *p, FILE *out);

/* ---- Make / unmake ----
 * Accepts pseudo-legal moves. After pos_make_move, call pos_mover_king_safe()
 * to reject moves that leave the mover's king attacked. */
void pos_make_move(Position *p, Move m);
void pos_unmake_move(Position *p, Move m);
void pos_make_null(Position *p);
void pos_unmake_null(Position *p);

/* True if the side to move is in check. */
bool pos_in_check(const Position *p);
/* After pos_make_move: true if the side that just moved left its own king safe. */
bool pos_mover_king_safe(const Position *p);

/* ---- Draw detection ---- */
bool pos_is_repetition(const Position *p);       /* any earlier occurrence within the reversible window */
bool pos_is_fifty_move_draw(const Position *p); /* caller must still rule out checkmate */
bool pos_insufficient_material(const Position *p);

/* ---- Low-level piece manipulation (position.c). Callers update the hash key. ---- */
void pos_put_piece(Position *p, Piece pc, Square s);
void pos_remove_piece(Position *p, Square s);
void pos_move_piece(Position *p, Square from, Square to);

/* Full recomputation of the Zobrist key (zobrist.c): FEN load, validation, debug checks. */
Key pos_compute_key(const Position *p);

#endif /* KM_POSITION_H */
