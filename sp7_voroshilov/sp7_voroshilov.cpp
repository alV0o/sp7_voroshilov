// sp7_voroshilov.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <conio.h>
#include <windows.h>

class Snake {
private:
	struct Node {
		int x;
		int y;
		Node* next;

		Node(int coordX, int coordY) : x(coordX), y(coordY), next(nullptr) {}
	};

	Node* head = nullptr;
	Node* tail = nullptr;
public:
	void AddFrame(char XorY, int plusOrMinus) {
		Node* newNode;
		if (head == nullptr) {
			newNode = new Node(4, 4);
			head = newNode;
			tail = newNode;
		}
		else {
			if (XorY == 'x') {
				newNode = new Node(head->x-plusOrMinus, head->y);
			}
			else newNode = new Node(head->x, head->y - plusOrMinus);
			newNode->next = head;
			head = newNode;
		}
		
	}

	void Move(char XorY, int plusOrMinus) { // x, -1 -- y, 1
		Node* newNode;

		if (XorY == 'x') {
			newNode = new Node(tail->x + plusOrMinus, tail->y);
		}
		else newNode = new Node(tail->x, tail->y + plusOrMinus);

		tail->next = newNode;

		tail = newNode;

		Node* temp = head;
		head = temp->next;

		delete temp;
	}

	int PrintArea(char(&area)[10][10]) {
		Node* temp = head;
		
		int outParam = 0;

		srand(time(NULL));

		int bonusX = rand() % 10;
		int bonusY = rand() % 10;
		int countBonuses = 0;
		
		for (int i = 0; i < 10; i++) {
			for (int j = 0; j < 10; j++) {
				if (area[i][j] != '+') area[i][j] = '-';
				else countBonuses++;
			}
		}

		while (temp != nullptr) {
			if (temp->x < 10 && temp->y < 10 && temp->x >= 0 && temp->y >= 0) {
				if (area[temp->y][temp->x] == 'x') return -1;
				
				else if (area[temp->y][temp->x] == '+') {
					outParam = 1;
					countBonuses--;
				}
				
				area[temp->y][temp->x] = 'x';
			}
			else return -1;

			temp = temp->next;
		}

		if (area[bonusX][bonusY] == '-' && countBonuses <1) area[bonusX][bonusY] = '+';

		for (int i = 0; i < 10; i++) {
			for (int j = 0; j < 10; j++) {
				std::cout << area[i][j] << " ";
			}
			std::cout << std::endl;
		}

		return outParam;
	}
};


int main()
{
	char area[10][10];

	Snake snake;

	char XorY = 'x';
	int plusOrMinus = 1;

	snake.AddFrame(XorY, plusOrMinus);

	while (true) {

		int areaPrint = snake.PrintArea(area);

		if (areaPrint == -1) {
			system("cls");
			std::cout << "You lose!!!" << std::endl;
			break;
		}


		if (areaPrint == 1) {
			snake.AddFrame(XorY, plusOrMinus);
		}

		if (_kbhit() == 1) {
			switch (_getch()) {
			case 'w':
				if (XorY != 'y') {
					XorY = 'y';
					plusOrMinus = -1;
				}
				break;
			case 's':
				if (XorY != 'y') {
					XorY = 'y';
					plusOrMinus = 1;
				}
				break;
			case 'a':
				if (XorY != 'x') {
					XorY = 'x';
					plusOrMinus = -1;
				}
				break;
			case 'd':
				if (XorY != 'x') {
					XorY = 'x';
					plusOrMinus = 1;
				}
				break;
			}
		}
		
		Sleep(500);

		snake.Move(XorY, plusOrMinus);

		system("cls");
	}
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
