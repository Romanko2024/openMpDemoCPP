// openMpDemoCPP.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <omp.h>
#include <climits>

using namespace std;
const int ROWS = 20000;
const int COLS = 10000;
vector<vector<int>> matrix(ROWS, vector<int>(COLS));

void init_matrix();
long long total_sum_parallel(int num_threads);
void find_min_row_parallel(int num_threads);

int main() {
    init_matrix();
    omp_set_nested(1);

    //Кільк. потоків.
    int threads_to_test = 8;
    double t1 = omp_get_wtime();

#pragma omp parallel sections
    {
        //секція 1 total_sum
    #pragma omp section
        {
            long long sum = total_sum_parallel(threads_to_test);
        #pragma omp critical
            cout << ">>> [Task 1] Total Sum: " << sum << endl;
        }

        //секція 2 find_min_row
    #pragma omp section
        {
            find_min_row_parallel(threads_to_test);
        }
    }
    double t2 = omp_get_wtime();
    cout << "\nTotal execution time: " << t2 - t1 << " seconds" << endl;
    return 0;
}

void init_matrix() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = (i + j) % 100;
        }
    }
    matrix[5][0] = -1000000;
}

long long total_sum_parallel(int num_threads) {
    long long total = 0;
    double start = omp_get_wtime();

#pragma omp parallel for reduction(+:total) num_threads(num_threads)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            total += matrix[i][j];
        }
    }

    double end = omp_get_wtime();
#pragma omp critical
    cout << "Sum task (" << num_threads << " threads) took: " << end - start << "s" << endl;

    return total;
}

void find_min_row_parallel(int num_threads) {
    long long global_min_sum = LLONG_MAX;
    int min_row_index = -1;
    double start = omp_get_wtime();

#pragma omp parallel for num_threads(num_threads)
    for (int i = 0; i < ROWS; i++) {
        long long current_row_sum = 0;
        for (int j = 0; j < COLS; j++) {
            current_row_sum += matrix[i][j];
        }

        // для оновл. глоб. міні.
#pragma omp critical
        {
            if (current_row_sum < global_min_sum) {
                global_min_sum = current_row_sum;
                min_row_index = i;
            }
        }
    }

    double end = omp_get_wtime();
#pragma omp critical
    {
        cout << "Min row task (" << num_threads << " threads) took: " << end - start << "s" << endl;
        cout << ">>> [Task 2] Min Row Index: " << min_row_index << " with sum: " << global_min_sum << endl;
    }
}