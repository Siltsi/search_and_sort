// utility.cpp
#include <iostream>
#include "utility.h"
#include "list.h"

void wait_for_enter()
{
    std::cout << "Press ENTER to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}

int user_inputs_positive_number()
{
    while (true)
    {
        int number;

        std::cin >> number;

        if (std::cin.fail() || number < 0)
        {
            std::cout << "Invalid input. Enter positive integer: ";

            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else if (number > 10000) {
            std::cout << "Max is 10000. Enter positive integer: ";
        }
        else
        {
            return number;
        }
    }
}

void generate_odd_data(List<Record> &list, int n)
{
    list.clear();
    for (int i = 0; i < n; i++)
    {
        list.insert(i, Record(2 * i + 1));
    }
}

void generate_unsorted_data(List<Record> &list, int n)
{
    list.clear();

    std::random_device rd;
    std::default_random_engine gen(rd());
    std::uniform_int_distribution<int> dist(0, 10 * n);

    for (int i = 0; i < n; i++)
    {
        list.insert(i, Record(dist(gen)));
    }
}

Error_code linear_search(const List<Record> &list, const Key &target, int &position)
{
    int s = list.size();

    for (position = 0; position < s; position++)
    {
        Record data;
        list.retrieve(position, data);

        if (data == target)
            return success;
    }
    position = -1;
    return not_present;
}

Error_code binary_search(const List<Record> &list, const Key &target, int &position)
{
    int low = 0;
    int high = list.size() - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        Record data;
        list.retrieve(mid, data);

        if (data == target)
        {
            position = mid;
            return success;
        }
        else if (data > target)
            high = mid - 1;
        else
            low = mid + 1;
    }
    position = -1;
    return not_present;
}

void print_list(const List<Record> &list, int sample_size)
{
    for (int i = 0; i < sample_size; i++)
    {
        Record x;
        list.retrieve(i, x);
        std::cout << x.the_key() << " ";
    }
    std::cout << std::endl;
}