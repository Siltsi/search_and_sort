// utility.h
#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <ctype.h>
#include <time.h>
#include <random>
#include <limits>
#include "key.h"
#include "error_code.h"
using namespace std;

template <class T>
class List;

void wait_for_enter();

int user_inputs_positive_number();

void generate_odd_data(List<Record> &list, int n);

void generate_unsorted_data(List<Record> &list, int n);

Error_code linear_search(const List<Record> &list, const Key &target, int &position);

Error_code binary_search(const List<Record> &list, const Key &target, int &position);

void print_list(const List<Record> &list, int sample_size);