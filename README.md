# MicroChess
Minimalist CECP compatible chess engine

# Features
 - 2821 characters source code
 - Full FIDE rules including under promotions
 - Basic Xboard/Winboard support

# How strong is it?
Since it draws against Oscar Toledo's Nanochess(1018 Elo) with both colors
it should be about equal in strength, see games in PGN file

# Limitations
 - No time control, fixed depth search
 - No 3-fold draw, 50 move rule, stalemate detection

# How to compile it?
gcc -O3 -fexpensive-optimizations MicroChess.c -o MicroChess

# Variable names
    O - orthogonals
    D - diagonals
    P - pawns
    K - knights
    S - Game state type
    T - Stack struct
    _ - game stack
    o - o
    b - board
    s - side
    e - en passant
    c - castling rights
    X - user source square
    Y - user target square
    V - best source square
    W - best target square
    n - nodes
    I - infinity
    a - CECP force flag
    C - material weights
    E - engine function
    l - depth
    m - ply
    A - alpha
    B - beta
    M - make move flag
    x - source square
    p - moving piece
    t - piece type
    d - move offset direction
    i - direction counter
    y - target square
    v - captured square
    w - captured piece
    f - old castling rights
    g - old en passsant square
    q - rook source square
    r - rook target square
    j - score
    h - user command

# If you want to learn how it works
[Move generator](https://github.com/maksimKorzh/ffrccmg/blob/main/ffrccmg.c)<br>
[JS Chess Book](https://maksimkorzh.github.io/chess/efficient_chess_programming.html)