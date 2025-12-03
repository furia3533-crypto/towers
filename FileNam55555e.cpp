#include <iostream>

unsigned int** GetMatrix(size_t n, size_t tower_for_rings = 0) {

    unsigned int** res = nullptr;
    res = new unsigned int* [3];
    for (size_t i = 0; i < 3; i++) {

        res[i] = new unsigned int [n] {0};

    }

    for (size_t i = 0; i < n; i++) {

        res[tower_for_rings][i] = n - i;

    }
    return res;
}

void PrintTower(unsigned int** tower, unsigned int n) {
    std::cout << std::endl << "Tower:" << std::endl;
    for (size_t i = n; i > 0; --i) {
        for (size_t j = 0; j < 3; ++j) {
            std::cout << tower[j][i - 1] << " ";
        }
        std::cout << std::endl;
    }
}

void SolveProblem(unsigned int** tower, unsigned int n, size_t tower_with_rings, size_t desired_tower, unsigned int how_many_rings, unsigned int* rings_count) {

    if (tower_with_rings == desired_tower) {
        return;
    }

    unsigned int unused_tower = 3 - desired_tower - tower_with_rings;
    if (how_many_rings > 1) {
        SolveProblem(tower, n, tower_with_rings, unused_tower, how_many_rings - 1, rings_count);
        auto index_to = rings_count[desired_tower];
        auto index_from = rings_count[tower_with_rings] - 1;
        rings_count[desired_tower]++;
        rings_count[tower_with_rings]--;
        tower[desired_tower][index_to] = tower[tower_with_rings][index_from];
        tower[tower_with_rings][index_from] = 0;
        PrintTower(tower, n);
        SolveProblem(tower, n, unused_tower, desired_tower, how_many_rings - 1, rings_count);
    }
    else {
        auto index_to = rings_count[desired_tower];
        auto index_from = rings_count[tower_with_rings] - 1;
        rings_count[desired_tower]++;
        rings_count[tower_with_rings]--;
        tower[desired_tower][index_to] = tower[tower_with_rings][index_from];
        tower[tower_with_rings][index_from] = 0;
        PrintTower(tower, n);
    }

}

int main() {
    unsigned int* rings_count = new unsigned int[3] {0};
    unsigned int n = 0;
    size_t tower_with_rings = 0;
    size_t desired_tower = 0;

    std::cout << "input nimber of rings: ";
    std::cin >> n;

    std::cout << "input number of initial tower with rings (< 3): ";
    std::cin >> tower_with_rings;
    auto** tower = GetMatrix(n, tower_with_rings);
    rings_count[tower_with_rings] = n;

    std::cout << "input number of desired tower with rings (< 3): ";
    std::cin >> desired_tower;

    PrintTower(tower, n);
    SolveProblem(tower, n, tower_with_rings, desired_tower, n, rings_count);
    //PrintTower(tower, n); // Последний раз распечатаем внутри SolveProblem в else

    for (size_t i = 0; i < 3; ++i) {
        delete[] tower[i];
    }
    delete[] tower;
    delete[] rings_count;
    return 0;
}
