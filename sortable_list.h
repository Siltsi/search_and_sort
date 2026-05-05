// sortable_list.h
#pragma once

#include "list.h"

template <class Record>
class Sortable_list : public List<Record>
{
public:
    void insertion_sort();
    void selection_sort();
    void quick_sort();
    void heap_sort();

private:
    void swap(int low, int high);
    int max_key(int low, int high);
    int partition(int low, int high);
    void build_heap();
    void insert_heap(const Record &current, int low, int high);
    void recursive_quick_sort(int low, int high);
};

template <class Record>
void Sortable_list<Record>::swap(int low, int high)
{
    Record temp;
    temp = this->entry[low];
    this->entry[low] = this->entry[high];
    this->entry[high] = temp;
}

template <class Record>
int Sortable_list<Record>::partition(int low, int high)
{
    Record pivot;
    int i, last_small;
    swap(low, (low + high) / 2);
    pivot = this->entry[low];
    last_small = low;
    for (i = low + 1; i <= high; i++)

        if (this->entry[i] < pivot)
        {
            last_small = last_small + 1;
            swap(last_small, i);
        }
    swap(low, last_small);
    return last_small;
}

template <class Record>
int Sortable_list<Record>::max_key(int low, int high)
{
    int largest, current;
    largest = low;
    for (current = low + 1; current <= high; current++)
        if (this->entry[largest] < this->entry[current])
            largest = current;
    return largest;
}

template <class Record>
void Sortable_list<Record>::build_heap()
{
    int low;
    for (low = this->count / 2 - 1; low >= 0; low--)
    {
        Record current = this->entry[low];
        insert_heap(current, low, this->count - 1);
    }
}

template <class Record>
void Sortable_list<Record>::insert_heap(const Record &current, int low, int high)
{
    int large;
    large = 2 * low + 1;
    while (large <= high)
    {
        if (large < high && this->entry[large] < this->entry[large + 1])
            large++;
        if (current >= this->entry[large])
            break;
        else
        {
            this->entry[low] = this->entry[large];
            low = large;
            large = 2 * low + 1;
        }
    }
    this->entry[low] = current;
}

template <class Record>
void Sortable_list<Record>::recursive_quick_sort(int low, int high)
{
    int pivot_position;
    if (low < high)
    {
        pivot_position = partition(low, high);
        recursive_quick_sort(low, pivot_position - 1);
        recursive_quick_sort(pivot_position + 1, high);
    }
}

template <class Record>
void Sortable_list<Record>::insertion_sort()
{
    int first_unsorted;
    int position;
    Record current;
    for (first_unsorted = 1; first_unsorted < this->count; first_unsorted++)
        if (this->entry[first_unsorted] < this->entry[first_unsorted - 1])
        {
            position = first_unsorted;
            current = this->entry[first_unsorted];
            do
            {
                this->entry[position] = this->entry[position - 1];
                position--;
            } while (position > 0 && this->entry[position - 1] > current);
            this->entry[position] = current;
        }
}

template <class Record>
void Sortable_list<Record>::selection_sort()
{
    for (int position = this->count - 1; position > 0; position--)
    {
        int max = max_key(0, position);
        swap(max, position);
    }
}

template <class Record>
void Sortable_list<Record>::quick_sort()
{
    recursive_quick_sort(0, this->count - 1);
}

template <class Record>
void Sortable_list<Record>::heap_sort()
{
    Record current;
    int last_unsorted;
    build_heap();
    for (last_unsorted = this->count - 1; last_unsorted > 0;
         last_unsorted--)
    {
        current = this->entry[last_unsorted];
        this->entry[last_unsorted] = this->entry[0];
        insert_heap(current, 0, last_unsorted - 1);
    }
}