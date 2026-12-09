# MicroChess
Minimalist CECP compatible chess engine

# Features
 - 2571 characters source code
 - Full FIDE rules including under promotions
 - Minimal Xboard/Winboard support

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
    F - material balance
    H - captured piece score
    J - positional score
    L - center bonus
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
    G - evaluation score
    x - source square
    p - moving piece
    t - piece type
    d - move offset direction
    i - direction counter
    y - target square
    v - captured square
    w - captured piece
    f - old castling rights
    g - old en passant square
    q - rook source square
    r - rook target square
    j - score
    h - user command

# If you want to learn how it works
[Move generator](https://github.com/maksimKorzh/ffrccmg/blob/main/ffrccmg.c)<br>
[JS Chess Book](https://maksimkorzh.github.io/chess/efficient_chess_programming.html)