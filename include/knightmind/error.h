#ifndef KM_ERROR_H
#define KM_ERROR_H

/*
 * knightmind/error.h - Status codes, assertions and allocation wrappers.
 * MODULE: board (foundation)   OWNER: Member 1
 * Depends on: types.h only.
 * Thread-safety: all functions are thread-safe.
 */

#include <stddef.h>
#include <knightmind/types.h>

/* ------------------------------------------------------------------ */
/* Status codes. KM_OK == 0; every error is negative.                 */
/* ------------------------------------------------------------------ */
typedef enum {
    KM_OK                =  0,

    /* Generic */
    KM_ERR_INVALID_ARG   = -1,   /* NULL pointer or out-of-range argument     */
    KM_ERR_NOMEM         = -2,   /* allocation failed                         */
    KM_ERR_IO            = -3,   /* file or stream failure                    */
    KM_ERR_NOT_INIT      = -4,   /* module used before its *_init()           */
    KM_ERR_OVERFLOW      = -5,   /* buffer, list or history capacity exceeded */
    KM_ERR_MISMATCH      = -6,   /* computed result differs from expected (tests, perft) */

    /* Position / FEN */
    KM_ERR_FEN_SYNTAX    = -20,  /* malformed FEN text                        */
    KM_ERR_FEN_PIECES    = -21,  /* bad piece placement field                 */
    KM_ERR_FEN_SIDE      = -22,  /* bad side-to-move field                    */
    KM_ERR_FEN_CASTLING  = -23,  /* bad castling field                        */
    KM_ERR_FEN_EP        = -24,  /* bad en-passant field                      */
    KM_ERR_FEN_CLOCKS    = -25,  /* bad halfmove / fullmove numbers           */
    KM_ERR_ILLEGAL_POS   = -26,  /* well-formed but impossible position       */

    /* Moves / notation */
    KM_ERR_ILLEGAL_MOVE  = -40,  /* move not legal in the given position      */
    KM_ERR_MOVE_SYNTAX   = -41,  /* malformed move text (UCI/SAN)             */
    KM_ERR_AMBIGUOUS     = -42,  /* SAN matches more than one legal move      */
    KM_ERR_PGN_SYNTAX    = -43,  /* malformed PGN                             */

    /* Protocol */
    KM_ERR_UCI_SYNTAX    = -60,  /* malformed UCI command                     */
    KM_ERR_UCI_UNKNOWN   = -61,  /* unknown command or option                 */
    KM_ERR_UCI_VALUE     = -62   /* option value out of range                 */
} KmStatus;

static inline bool km_ok(KmStatus s)     { return s == KM_OK; }
static inline bool km_failed(KmStatus s) { return s != KM_OK; }

/*
 * km_status_str - human-readable description of a status code.
 * Returns a static string; never NULL, never freed by the caller.
 */
const char *km_status_str(KmStatus status);

/* ------------------------------------------------------------------ */
/* Assertions                                                         */
/* KM_ASSERT is active only when KM_DEBUG is defined (debug/asan).    */
/* KM_FATAL always terminates; reserved for broken internal invariants*/
/* ------------------------------------------------------------------ */

/* Prints "file:line: message" to stderr and calls abort(). */
void km_fatal_impl(const char *file, int line, const char *msg);

#define KM_FATAL(msg) km_fatal_impl(__FILE__, __LINE__, (msg))

#ifdef KM_DEBUG
  #define KM_ASSERT(cond)                                              \
      do { if (!(cond)) km_fatal_impl(__FILE__, __LINE__,              \
                                      "assertion failed: " #cond); } while (0)
#else
  #define KM_ASSERT(cond) ((void)0)
#endif

/* Propagate an error from a callee: `KM_TRY(fen_parse(&pos, fen));` */
#define KM_TRY(expr)                                                   \
    do { KmStatus km_try_st_ = (expr);                                 \
         if (km_try_st_ != KM_OK) return km_try_st_; } while (0)

/* ------------------------------------------------------------------ */
/* Allocation wrappers (init-time use only; never call during search) */
/* ------------------------------------------------------------------ */

/*
 * km_aligned_alloc - allocate zero-initialised memory aligned to `alignment`.
 * @alignment: power of two, >= sizeof(void *)
 * @size:      bytes requested (> 0)
 * Returns NULL on failure; caller then returns KM_ERR_NOMEM.
 * Ownership: caller; release with km_aligned_free().
 */
void *km_aligned_alloc(size_t alignment, size_t size);

/* Releases memory from km_aligned_alloc(). Accepts NULL. */
void km_aligned_free(void *ptr);

#endif /* KM_ERROR_H */
