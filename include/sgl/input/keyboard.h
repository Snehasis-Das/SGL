#pragma once

namespace sgl
{
    enum class Key
    {
        A = 'A',
        B = 'B',
        C = 'C',
        D = 'D',
        E = 'E',
        F = 'F',
        G = 'G',
        H = 'H',
        I = 'I',
        J = 'J',
        K = 'K',
        L = 'L',
        M = 'M',
        N = 'N',
        O = 'O',
        P = 'P',
        Q = 'Q',
        R = 'R',
        S = 'S',
        T = 'T',
        U = 'U',
        V = 'V',
        W = 'W',
        X = 'X',
        Y = 'Y',
        Z = 'Z',

        SPACE = 0x20,

        ESCAPE = 0x1B,

        LEFT  = 0x25,
        UP    = 0x26,
        RIGHT = 0x27,
        DOWN  = 0x28
    };

    enum class MouseButton
    {
        LEFT = 0,
        RIGHT,
        MIDDLE
    };

    bool isKeyDown(Key key);

    bool isKeyPressed(Key key);

    bool isKeyReleased(Key key);
}