#include <iostream>
#include <fstream>

void findComponent(int v, int componentID, int N, int** matrix, int* components) {
    
    components[v] = componentID;

    
    for (int neighbor = 0; neighbor < N; ++neighbor) {
        
        if (matrix[v][neighbor] == 1 && components[neighbor] == 0) {
            findComponent(neighbor, componentID, N, matrix, components);
        }
    }
}

int main() {
    std::ifstream inputFile("input.txt");

    if (!inputFile.is_open()) {
        std::cerr << "Не удалось открыть файл input.txt" << std::endl;
        return 1;
    }

    int N;
    inputFile >> N;

    
    int** matrix = new int* [N];
    for (int i = 0; i < N; ++i) {
        matrix[i] = new int[N];
    }

  
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            inputFile >> matrix[i][j];
        }
    }
    inputFile.close();

  
    int* components = new int[N];
    for (int i = 0; i < N; ++i) {
        components[i] = 0;
    }

    int componentCount = 0;

  
    for (int i = 0; i < N; ++i) {
        if (components[i] == 0) { 
            componentCount++;     
            findComponent(i, componentCount, N, matrix, components);
        }
    }

  
    std::cout << "Принадлежность вершин компонентам связности:" << std::endl;
    for (int i = 0; i < N; ++i) {
        std::cout << (i + 1) << " - " << components[i] << std::endl;
    }
    std::cout << "Количество компонентов связности в графе: " << componentCount << std::endl;

   
    for (int i = 0; i < N; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
    delete[] components;

    return 0;
}