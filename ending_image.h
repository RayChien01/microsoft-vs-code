#pragma once

inline constexpr int ending_rows = 18;
inline constexpr int ending_columns = 32;

inline constexpr unsigned char ending_palette[][3] =
{
    {93, 88, 82},
    {85, 82, 74},
    {215, 215, 204},
    {119, 115, 107},
    {96, 93, 87},
    {183, 182, 176},
    {222, 220, 216},
    {201, 197, 194},
    {178, 174, 170},
    {135, 126, 121},
    {255, 217, 198},
    {206, 131, 104},
    {112, 106, 101},
    {254, 212, 192},
    {236, 169, 140},
    {168, 164, 160},
    {150, 107, 92},
    {130, 92, 78},
    {25, 23, 19},
    {175, 103, 88},
    {254, 252, 251},
    {53, 54, 51},
    {0, 0, 0},
    {211, 204, 202},
    {154, 141, 131},
    {233, 202, 174}
};

inline constexpr char ending_pixels[ending_rows][ending_columns + 1] =
{
    "aaaaaaaaabacdeefghaaaaaaaaeaeaab",
    "eeeaaaaaaaacdijklhgeaaaaaeaaeeea",
    "eeaaaaaaaaacdmnooodiaaaeeaeaaeea",
    "aaeaaaaaaaacdpoqoqodaaaaaaaaaaee",
    "aaeaaaaaaaacdersosraaaaaaaaaaeae",
    "aeaaaaaaaaacdlontoolaaaaaaaaeaee",
    "eeeeaaaaaaacdolollloaaaaaaaaaaaa",
    "eeeeeaaaaaacdenlnlleaaaaaaaaaaaa",
    "eeaaaaaaaaacdeoootlusvaaaaaaaaaa",
    "aeaaaaaaaaavvsllltluswssvaaaaaaa",
    "aaaaaaaaassvvslllxuysssssvaaaaaa",
    "aaaaaaaeaswwwollxxxxsssswseaaaae",
    "aaaaeaaaawvswullsxuxsswswseeeaee",
    "aeeeaeeaaawsvzzzsxuusswswsseeeee",
    "aeeaaaeaaasvszzyssuusswwwwseeeee",
    "eeaaaaaaaavswwyywsuuxswwwwseeeee",
    "eeeeaaaaaaswwwwwwsxuxswwwwsseeee",
    "eeeeeeaaaaawwwwwwsxuxswwwwwseeea"
};
