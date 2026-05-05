// main.cpp
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include "list.h"
#include "key.h"
#include "utility.h"
#include "sortable_list.h"

// printing block of performance data
void print_block(const std::string &name, int cmp[], int asg[], int time[])
{
    std::cout << name << "\n";

    // comparisons
    std::cout << std::setw(18) << "comparisons";
    for (int i = 0; i < 10; i++)
        std::cout << std::setw(14) << cmp[i];
    std::cout << "\n";

    // assignments
    std::cout << std::setw(18) << "assignments";
    for (int i = 0; i < 10; i++)
        std::cout << std::setw(14) << asg[i];
    std::cout << "\n";

    // operations
    std::cout << std::setw(18) << "operations";
    for (int i = 0; i < 10; i++)
        std::cout << std::setw(14) << (cmp[i] + asg[i]);
    std::cout << "\n";

    // time
    std::cout << std::setw(18) << "time (us)";
    for (int i = 0; i < 10; i++)
        std::cout << std::setw(14) << time[i];
    std::cout << "\n\n";
};

// 1p
void run_linear_search()
{
    std::cout << "Enter size of data: ";
    int n = user_inputs_positive_number();

    std::cout << "Enter value to search: ";
    int search_value = user_inputs_positive_number();

    List<Record> data;
    generate_odd_data(data, n);

    Key::comparisons = 0;
    Key::assignments = 0;

    int position;
    Key target(search_value);

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    
    if (linear_search(data, target, position) == success)
        std::cout << "Value found in entry " << position + 1 << std::endl;
    else
        std::cout << "Value was not found" << std::endl;
    
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    int time = std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();
    
    std::cout << "Comparisons: " << Key::comparisons << std::endl
              << "Assignments: " << Key::assignments << std::endl
              << "Operations: " << (Key::comparisons + Key::assignments) << std::endl
              << "Time taken: " << time << " us" << std::endl;
}

// 2p
void run_binary_search()
{
    std::cout << "Enter size of data: ";
    int n = user_inputs_positive_number();

    std::cout << "Enter value to search: ";
    int search_value = user_inputs_positive_number();

    List<Record> data;
    generate_odd_data(data, n);

    Key::comparisons = 0;
    Key::assignments = 0;

    int position;
    Key target(search_value);

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();

    if (binary_search(data, target, position) == success)
        std::cout << "Value found in entry " << position + 1 << std::endl;
    else
        std::cout << "Value was not found" << std::endl;

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    int time = std::chrono::duration_cast<std::chrono::microseconds>(end -begin).count();

    std::cout << "Comparisons: " << Key::comparisons << std::endl
              << "Assignments: " << Key::assignments << std::endl
              << "Operations: " << (Key::comparisons + Key::assignments) << std::endl
              << "Time taken: " << time << " us" << std::endl;    
}

// 3p and 4p
void run_sorting(int version)
{
    if (version != 0 && version != 1)
        return;

    std::cout << "Enter data size to sort: ";
    int n = user_inputs_positive_number();

    std::cout << "Enter sample size: ";
    int sample_size = user_inputs_positive_number();
    while (sample_size > n || sample_size < 0)
    {
        std::cout << "Invalid size. Must be 0 - data size" << std::endl;
        std::cout << "Enter sample size: ";
        sample_size = user_inputs_positive_number();
    }

    Sortable_list<Record> data;
    generate_unsorted_data(data, n);

    if (sample_size != 0)
    {
        std::cout << "data sample (before sorting): ";
        print_list(data, sample_size);
    }

    std::cout << std::endl;

    Key::comparisons = 0;
    Key::assignments = 0;

    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    if (version == 0)
        data.insertion_sort();
    else
        data.quick_sort();

    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    int time = std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();

    int comparisons = Key::comparisons;
    int assignments = Key::assignments;

    std::cout << "data sample (after sorting): ";
    print_list(data, sample_size);

    std::cout << std::endl
              << "Comparisons: " << comparisons << std::endl
              << "Assignments: " << assignments << std::endl
              << "Operations: " << (comparisons + assignments) << std::endl
              << "Time taken: " << time << " us" << std::endl;
}

// 5p
void run_performance()
{
    std::cout << "Enter max data size to sort: ";
    int max = user_inputs_positive_number();

    // Insertion sort
    int ins_cmp[10];
    int ins_asgn[10];
    int ins_time[10];

    // Selection sort
    int sel_cmp[10];
    int sel_asgn[10];
    int sel_time[10];

    // Quick sort
    int qck_cmp[10];
    int qck_asgn[10];
    int qck_time[10];

    // Heap sort
    int hp_cmp[10];
    int hp_asgn[10];
    int hp_time[10];

    for (int i = 1; i <= 10; i++)
    {
        int size = i * max / 10;

        Sortable_list<Record> data;
        generate_unsorted_data(data, size);

        Sortable_list<Record> a = data;
        Sortable_list<Record> b = data;
        Sortable_list<Record> c = data;
        Sortable_list<Record> d = data;

        // Insertion sort
        Key::comparisons = 0;
        Key::assignments = 0;
        std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
        a.insertion_sort();
        std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
        int time = std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();

        ins_cmp[i - 1] = Key::comparisons;
        ins_asgn[i - 1] = Key::assignments;
        ins_time[i - 1] = time;

        // Selection sort
        Key::comparisons = 0;
        Key::assignments = 0;
        begin = std::chrono::steady_clock::now();
        b.selection_sort();
        end = std::chrono::steady_clock::now();
        time = std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();

        sel_cmp[i - 1] = Key::comparisons;
        sel_asgn[i - 1] = Key::assignments;
        sel_time[i - 1] = time;

        // Quick sort
        Key::comparisons = 0;
        Key::assignments = 0;
        begin = std::chrono::steady_clock::now();
        c.quick_sort();
        end = std::chrono::steady_clock::now();
        time = std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();

        qck_cmp[i - 1] = Key::comparisons;
        qck_asgn[i - 1] = Key::assignments;
        qck_time[i - 1] = time;

        // Heap sort
        Key::comparisons = 0;
        Key::assignments = 0;
        begin = std::chrono::steady_clock::now();
        d.heap_sort();
        end = std::chrono::steady_clock::now();
        time = std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count();

        hp_cmp[i - 1] = Key::comparisons;
        hp_asgn[i - 1] = Key::assignments;
        hp_time[i - 1] = time;
    }

    std::cout << std::left;

    std::cout << std::setw(18) << "size:";
    for (int i = 1; i <= 10; i++)
    {
        std::cout << std::setw(14) << i * max / 10;
    }
    std::cout << "\n\n";

    print_block("insertion_sort", ins_cmp, ins_asgn, ins_time);
    print_block("selection_sort", sel_cmp, sel_asgn, sel_time);
    print_block("quick_sort", qck_cmp, qck_asgn, qck_time);
    print_block("heap_sort", hp_cmp, hp_asgn, hp_time);
}

int main()
{
    while (true)
    {
        std::cout << "1) Linear searching" << std::endl
                  << "2) Binary searching" << std::endl
                  << "3) n^2 type sorting" << std::endl
                  << "4) n * log( n ) type of sorting" << std::endl
                  << "5) Sorting algorithms performance inspection" << std::endl
                  << "6) Quit" << std::endl
                  << std::endl
                  << "Your choice: ";

        int choice = user_inputs_positive_number();

        switch (choice)
        {
        case 1:
            run_linear_search();
            break;
        case 2:
            run_binary_search();
            break;
        case 3:
            run_sorting(0);
            break;
        case 4:
            run_sorting(1);
            break;
        case 5:
            run_performance();
            break;
        case 6:
            return 0;
            break;
        default:
            std::cout << "Invalid choice" << std::endl;
        }
        wait_for_enter();
        std::cout << std::endl;
    }
}