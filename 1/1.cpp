#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <stdlib.h>
#include <list>

using namespace std;

#define ARRIBA 72
#define IZQUIERDA 75
#define DERECHA 77
#define ABAJO 80


void gotoxy(int x, int y) {

	HANDLE hcon;
	hcon = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD dwPos;
	dwPos.X = x;
	dwPos.Y = y;

	SetConsoleCursorPosition(hcon, dwPos);

}

void OcultarCursor() {
	HANDLE hcon;
	hcon = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO pt;
	pt.dwSize = 50;
	pt.bVisible = FALSE;

	SetConsoleCursorInfo(hcon, &pt);

}

void pintar_limites() {
	for (int i = 2; i < 77; i++) {
		gotoxy(i, 3); printf("%c", 205);
		gotoxy(i, 29); printf("%c", 205);
	}
	for (int i = 4; i < 29; i++) {
		gotoxy(2, i); printf("%c", 186);
		gotoxy(77, i); printf("%c", 186);
	}

	gotoxy(2, 3); printf("%c", 201);
	gotoxy(2, 29); printf("%c", 200);
	gotoxy(77, 3); printf("%c", 187);
	gotoxy(77, 29); printf("%c", 188);
}

class NAVE {
	int x, y;
	int corazones;
	int vidas;

public:
	NAVE(int _x, int _y, int _corazones, int _vidas) : x(_x), y(_y), corazones(_corazones), vidas(_vidas) {}
	int X() { return x; }
	int Y() { return y; }
	int Vid() { return vidas; }
	void Cor() { corazones--; }
	void pintar();
	void borrar();
	void mover();
	void pintar_corazones();
	void morir();
};

void NAVE::pintar() {
	gotoxy(x, y);     printf("  %c", 143);
	gotoxy(x, y + 1); printf(" %c%c%c", 40, 207, 41);
	gotoxy(x, y + 2); printf("%c%c %c%c", 60, 190, 190, 62);
}
void NAVE::borrar() {
	gotoxy(x, y);    printf("        ");
	gotoxy(x, y + 1);  printf("        ");
	gotoxy(x, y + 2);  printf("        ");
}

void NAVE::mover() {
	if (_kbhit()) {
		char tecla = _getch();
		borrar();
		if (tecla == IZQUIERDA && x > 3) x--;
		if (tecla == DERECHA && x + 6 < 77) x++;
		if (tecla == ARRIBA && y > 4) y--;
		if (tecla == ABAJO && y + 3 < 29) y++;
		if (tecla == 'e') corazones--;
		pintar();
		pintar_corazones();
	}
}

void NAVE::pintar_corazones() {

	gotoxy(50, 2); printf("VIDA %d ", vidas);
	gotoxy(64, 2); printf("Salud");
	gotoxy(70, 2); printf("     ");

	for (int i = 0; i < corazones; i++) {

		gotoxy(70 + i, 2); printf("%c", 219);
	}
}

void NAVE::morir() {
	if (corazones == 0) {
		borrar();
		gotoxy(x, y); printf("     **  ");
		gotoxy(x, y + 1); printf("  **** ");
		gotoxy(x, y + 2); printf("   **  ");

		Sleep(200);

		borrar();
		gotoxy(x, y);   printf(" * ** *");
		gotoxy(x, y + 1); printf("  **** ");
		gotoxy(x, y + 2); printf(" * ** *");
		Sleep(200);

		borrar();
		vidas--;
		corazones = 3;
		pintar_corazones();
		pintar();
	}

}

class AST {
	int x, y;
public:
	AST(int _x, int _y) : x(_x), y(_y) {}
	void pintar();
	void mover();
	void choque(class NAVE& N);
	int X() { return x; }
	int Y() { return y; }
};

void AST::pintar() {
	gotoxy(x, y); printf("%c", 254);

}

void AST::mover() {
	gotoxy(x, y); printf(" ");
	y++;
	if (y > 28) {
		x = rand() % 71 + 4;
		y = 4;

	}
	pintar();

}

void AST::choque(class  NAVE& N) {
	if (x >= N.X() && x < N.X() + 6 && y >= N.Y() && y <= N.Y() + 2)
	{
		N.Cor();
		N.borrar();
		N.pintar();
		N.pintar_corazones();
		x = rand() % 71 + 4;
		y = 4;
	}
};

class BALA {
	int x, y;
public:
	BALA(int _x, int _y) : x(_x), y(_y) {}
	int X() { return x; }
	int Y() { return y; }
	void mover();
	bool fuera();

};

void BALA::mover() {
	gotoxy(x, y); printf(" ");
	y--;
	gotoxy(x, y); printf("*");

}

bool BALA::fuera() {
	if (y == 4) return true;
	return false;
}


int main() {

	OcultarCursor();
	pintar_limites();
	NAVE N(29, 20, 3, 3);
	N.pintar();
	N.pintar_corazones();

	list<AST*> A;
	list<AST*> ::iterator itA;

	for (int i = 0; i < 3; i++) {
		A.push_back(new AST(rand() % 71 + 3, rand() % 5 + 4));

	}

	list<BALA*> B;
	list<BALA*>::iterator it;

	bool game_over = false;
	int puntos = 0;
	while (!game_over) {

		gotoxy(4, 2); printf("Puntos %d", puntos);

		if (_kbhit())
		{
			char tecla = _getch();
			if (tecla == 'a')
				B.push_back(new BALA(N.X() + 2, N.Y() - 1));
		}

		for (it = B.begin(); it != B.end(); )
		{
			(*it)->mover();

			if ((*it)->fuera()) {
				gotoxy((*it)->X(), (*it)->Y()); printf(" ");
				delete (*it);
				it = B.erase(it);
			}
			else {
				++it;
			}
		}
		for (itA = A.begin(); itA != A.end(); itA++) {
			(*itA)->mover();
			(*itA)->choque(N);

		}

		for (itA = A.begin(); itA != A.end();) {
			bool asteroide_eliminado = false;
			for (it = B.begin(); it != B.end();) {

				if ((*itA)->X() == (*it)->X() && ((*itA)->Y() + 1 == (*it)->Y() || (*itA)->Y() == (*it)->Y()))
				{
					gotoxy((*it)->X(), (*it)->Y()); printf(" ");
					delete(*it);
					it = B.erase(it);

					A.push_back(new AST(rand() % 71 + 3, 4));
					gotoxy((*itA)->X(), (*itA)->Y()); printf(" ");
					delete(*itA);
					itA = A.erase(itA);
					asteroide_eliminado = true;

					puntos += 5;
					break;
				}
				else {
					++it;
				}
			}
			if (!asteroide_eliminado) {
				++itA;
			}
		}

		if (N.Vid() == 0) game_over = true;
		N.morir();
		N.mover();
		Sleep(30);

	}
	return 0;

}