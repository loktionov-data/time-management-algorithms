#ifndef TIMEMANAGER_TESTS_H
#define TIMEMANAGER_TESTS_H

#include <string>
#include "../src/scheduler.h"

void test_greedy(const std::string& file);

void test_dp(const std::string& file);

void test_compare(const std::string& file);

void test_mass_generated(Scheduler sheduler);
#endif
