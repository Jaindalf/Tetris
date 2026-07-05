#include <cmath>
#include <iomanip>
#include <iostream>
#include <strings.h>
#include <vector>
#include <windows.h>

using namespace std;
int ScreenWidth = 80;
int ScreenHeight = 30;

int FieldHeight = 18;
int FieldWidth = 12;
wstring tetromino[7];
unsigned char *pField = new unsigned char[FieldHeight * FieldWidth];

int Rotate(int px, int py, int r) {
  int pi = 0;
  switch (r % 4) {
  case 0:
    pi = py * 4 + px;
    break;

  case 1:
    pi = py + 12 - (4 * px);
    break;

  case 2:
    pi = 15 - (4 * py) - px;

    break;

  case 3:
    pi = 3 - py + (4 * px);

    break;
  }
  return pi;
}

void convert(wstring tet) {
  wstring block[4][4];
  int index = 0;
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      block[r][c] = tet[index++];
    }
  }

  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      // std::setw(4) keeps columns aligned if numbers have different digits
      std::wcout << std::setw(4) << block[r][c];
    }
    std::wcout << std::endl; // New line after each row
  }

  wstring block_ninety[4][4];
  wstring tet_ninety;
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      int ri = Rotate(c, r, 2); // index at which 0,0  goes
      wcout << "Tet[" << ri << "]" << ": " << tet[ri] << endl;
      block_ninety[r][c] = tet[ri];
    }
  }

  std::wcout << L"ROTATING 90 DEGREES" << std::endl;

  for (int rw = 0; rw < 4; rw++) {
    for (int cw = 0; cw < 4; cw++) {
      // std::setw(4) keeps columns aligned if numbers have different digits
      std::wcout << std::setw(4) << block_ninety[rw][cw];
    }
    std::wcout << std::endl; // New line after each row
  }
}

bool DoesPieceFit(
    int nTetromino, int nRotation, int Posx,
    int Posy) { // posx and posy are the top left coords of  the  tetromino

  for (int px = 0; px < 4; px++) {
    for (int py = 0; py < 4; py++) {

      int pi = Rotate(px, py, nRotation);

      int fi = (Posy + py) * FieldWidth + (Posx + px);

      // Out of bounds check
      if (Posx + px >= 0 && Posx + px < FieldWidth) {
        if (Posy + py >= 0 && Posy + py < FieldHeight) {
          if (tetromino[nTetromino][pi] == L'X' && pField[fi] != 0) {
            return false;
          }
        }
      }
    }
  }

  return true;
}

int main() {

  // Create screen buffer
  wchar_t *screen = new wchar_t[ScreenWidth * ScreenHeight];

  for (size_t i = 0; i < ScreenWidth * ScreenHeight; i++) {
    screen[i] = L' ';
  }

  DWORD dwBytesWritten = 0;

  HANDLE hConsole = CreateConsoleScreenBuffer(
      GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);

  SetConsoleActiveScreenBuffer(hConsole);

  // Set the console buffer size
  COORD size = {(SHORT)ScreenWidth, (SHORT)ScreenHeight};

  if (!SetConsoleScreenBufferSize(hConsole, size)) {
    cout << "SCREEN RESIZE FAIL";
  }

  // Set the visible window
  SMALL_RECT rect = {0, 0, (SHORT)(ScreenWidth - 1), (SHORT)(ScreenHeight - 1)};
  if (!SetConsoleWindowInfo(hConsole, TRUE, &rect)) {
    cout << "SCREEN INFO FAIL";
  }

  for (size_t x = 0; x < FieldWidth; x++) {
    for (size_t y = 0; y < FieldHeight; y++) {

      pField[y * FieldWidth + x] =
          (x == 0 || x == FieldWidth - 1 || y == FieldHeight - 1) ? 9 : 0;
    }
  }

  tetromino[0].append(L"..X...X...X...X."); // I
  tetromino[1].append(L"..X..XX...X....."); // T
  tetromino[2].append(L".....XX..XX....."); // O
  tetromino[3].append(L"..X..XX..X......"); // Z
  tetromino[4].append(L".X...XX...X....."); // S
  tetromino[5].append(L".X...X...XX....."); // L
  tetromino[6].append(L"..X...X..XX....."); // J

  bool gameOver = 0;
  bool keyPressed[4];
  int nCurrentPiece = 3;
  int nCurrentRotation = 0;
  int nCurrentX = FieldWidth / 2;
  int nCurrentY = 0;

  int nForceTarget = 20;
  int nForceItr = 0;
  bool bForcePiece = false;
  bool bRotateHold = true;
  vector<int> vLines;
  int score = 0;
  int nPieceCount = 0;
  while (!gameOver) {

    // Timing
    Sleep(50);
    nForceItr++;
    bForcePiece = (nForceItr == nForceTarget);

    // Input

    for (int k = 0; k < 4; k++) // R   L   D Z
      keyPressed[k] =
          (0x8000 & GetAsyncKeyState((unsigned char)("\x27\x25\x28Z"[k]))) != 0;

    // Game Logic

    if (keyPressed[0]) {
      if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX + 1,
                       nCurrentY)) {
        nCurrentX += 1;
      }
    }

    else if (keyPressed[1]) {
      if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX - 1,
                       nCurrentY)) {
        nCurrentX -= 1;
      }

    }

    else if (keyPressed[2]) {
      if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX,
                       nCurrentY + 1)) {
        nCurrentY += 1;
      }

    }

    else if (keyPressed[3]) {

      if (DoesPieceFit(nCurrentPiece, nCurrentRotation + 1, nCurrentX,
                       nCurrentY) &&
          bRotateHold) {
        nCurrentRotation = (nCurrentRotation + 1) % 4;
      }
      bRotateHold = false;
    } else {
      bRotateHold = true;
    }

    if (bForcePiece) {
      nForceItr = 0;
      nPieceCount++;
      if (nPieceCount % 10 == 0)
        if (nForceTarget >= 10)
          nForceTarget--;

      // bForcePiece = false;
      if (DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX,
                       nCurrentY + 1)) {
        nCurrentY += 1;
      }

      else {
        // Store the piece in the screen

        for (int px = 0; px < 4; px++) {
          for (int py = 0; py < 4; py++) {
            if (tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] !=
                L'.') {
              pField[(nCurrentY + py) * FieldWidth + (nCurrentX + px)] =
                  nCurrentPiece + 1;
            }
          }
        }

        // Check for hz lines
        for (int py = 0; py < 4; py++) {
          if (nCurrentY + py < FieldHeight - 1) {
            bool bline = true;

            for (int px = 1; px < FieldWidth - 1;
                 px++) // aviod checking the boundaries of field  for lines
            {
              if (pField[((nCurrentY + py) * FieldWidth) + px] == 0) {
                bline = false;
              }
            }

            if (bline) {
              for (int px = 1; px < FieldWidth - 1; px++) {
                pField[((nCurrentY + py) * FieldWidth) + px] = 8;
              }
              vLines.push_back(nCurrentY + py);
            }
          }
        }
        score += 25;
        if (!vLines.empty()) {
          score = score + (std::pow(vLines.size(), 2)) * 100;
        }

        // Choose next piece
        nCurrentX = FieldWidth / 2;
        nCurrentY = 0;
        nCurrentRotation = 0;
        nCurrentPiece = rand() % 7;

        // Check if it fits
        gameOver = !(DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX,
                                  nCurrentY));
      }
    }

    // Draw player field
    for (int x = 0; x < FieldWidth; x++) {
      for (int y = 0; y < FieldHeight; y++) {

        screen[(y + 2) * ScreenWidth + (x + 2)] =
            L" ABCDEFG=#"[pField[y * FieldWidth + x]];
      }
    }

    // Draw Current  Piece

    for (int px = 0; px < 4; px++) {
      for (int py = 0; py < 4; py++) {

        if (tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] !=
            L'.') {
          screen[((nCurrentY + py + 2) * ScreenWidth) + (nCurrentX + px + 2)] =
              nCurrentPiece + 65;
        }
      }
    }

    swprintf_s(&screen[2 * ScreenWidth + FieldWidth + 6], 16, L"SCORE: %8d",
               score);

    if (!vLines.empty()) {

      WriteConsoleOutputCharacterW(hConsole, screen, ScreenWidth * ScreenHeight,
                                   {0, 0}, &dwBytesWritten);

      Sleep(500);
      //
      for (auto &v : vLines) {
        for (int px = 1; px < FieldWidth - 1; px++) {

          for (int py = v; py > 0; py--) // Keep moving upwards
          {
            pField[(py * FieldWidth) + px] =
                pField[((py - 1) * FieldWidth) + px];
          }
          // Set the top row as 0
          pField[px] = 0;
        }
      }

      vLines.clear();
    }

    WriteConsoleOutputCharacterW(hConsole, screen, ScreenWidth * ScreenHeight,
                                 {0, 0}, &dwBytesWritten);
  }
}
