//
// Created by 14902 on 2023/3/7.
//

#pragma once
#ifndef JVL_ENCRYPT_H
#define JVL_ENCRYPT_H

#include "iostream"
#include "fstream"
#include "string.h"

char* decrypt_file_xor(const char *filename, const char *key, int& size);

void encrypt_file_xor(const std::string& input_file, const std::string& output_file, const char key[]);

#endif //JVL_ENCRYPT_H
