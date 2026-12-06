#pragma once

#include <vector>

// PRE: Given a positive integer n and a puzzle board of size n^2 * n^2
// POST: true if the board satisfies the rule 1
bool check_all_rows(const int n, const std::vector<std::vector<int>>& board);

// PRE: Given a positive integer n and a puzzle board of size n^2 * n^2
// POST: true if the board satisfies the rule 2
bool check_antidiag(const int n, const std::vector<std::vector<int>>& board);

// PRE: Given a positive integer n and a puzzle board of size n^2 * n^2
// POST: true if the board satisfies the rule 3
bool check_all_subboxes(const int n, const std::vector<std::vector<int>>& board);
