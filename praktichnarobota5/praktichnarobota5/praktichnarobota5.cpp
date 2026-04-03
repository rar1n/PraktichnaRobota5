#include <iostream>
#include <Windows.h>

const int mrows = 100;
const int mcolumns = 100;

template <typename T>
T abs(T x) {
	return (x < 0) ? -x : x;
}

template <typename T>
class Matrix {
	int rows, columns;
	T mat[mrows][mcolumns];

public: 
	Matrix(int r, int c) : rows(r), columns(c) {}

	void input() {
		std::cout << "Введіть матрицю: \n";
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < columns; j++)
				std::cin >> mat[i][j];
	}

	void print() {
		std::cout << "Матриця: \n";
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < columns; j++)
				std::cout << mat[i][j] << "\t";
			std::cout << std::endl;
		}
	}

	int countngtvwith0rows() {
		int count = 0;
		for (int i = 0; i < rows; i++) {
			bool has0 = false;
			for (int j = 0; j < columns; j++)
				if (mat[i][j] == 0) has0 = true;
			if (has0) {
				for (int j = 0; j < columns; j++)
					if (mat[i][j] < 0) count++;
			}
		}
		return count;
	}

	T sumafterfrstpositive() {
		bool frstpositivefound = false;
		T sum = 0;
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < columns; j++) {
				if (frstpositivefound)
					sum += abs(mat[i][j]);
				else if (mat[i][j] > 0)
					frstpositivefound = true;
			}
		}
		return sum;
	}
	void sort() {
		int size = rows * columns;
		T flat[mrows * mcolumns];
		int k = 0;
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < columns; j++)
				flat[k++] = mat[i][j];

		for (int i = 0; i < size - 1; i++) {
			for (int j = 0; j < size - i - 1; j++) {
				if (abs(flat[j]) < abs(flat[j + 1])) {
					T temp = flat[j];
					flat[j] = flat[j + 1];
					flat[j + 1] = temp;
				}
			}
		}

		k = 0;
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < columns; j++)
				mat[i][j] = flat[k++];
	}
	
};

int main() {
	SetConsoleOutputCP(1251);
	SetConsoleCP(1251);
	int rows, columns;

	std::cout << "Введіть кількість рядків: ";
	std::cin >> rows;
	std::cout << "Введіть кількість стовпців: ";
	std::cin >> columns;
	Matrix<int> m(rows, columns);
	m.input();

	std::cout << "Кількість від'ємних елементів у рядках з нулем: " << m.countngtvwith0rows() << std::endl;
	
	std::cout << "Сума модулів елеменитів після першого додатного: " << m.sumafterfrstpositive() << std::endl;
	
	m.sort();
	std::cout << "Матриця після сортування за спаданням модулів: \n";
	m.print();

	return 0;
}