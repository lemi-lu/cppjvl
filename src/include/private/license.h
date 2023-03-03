#pragma once

#include <iostream>
#include <cstdlib>
#include "logger.h"

//'f'
#define LM_Foundation                 0
//'b'
#define LM_Bar_Code                   1
//'c'
#define LM_Caliper                    2
//'m'
#define LM_Matching                   3
//'i'
#define LM_Deep_Learning_Inference    4
//'t'
#define LM_Deep_Learning_Training     5
//'e'
#define LM_Edge_Learning              6
#define MAX_LICENSE_MODULE            32

extern int verify_license(int m, int b, int *c);

extern int get_license_infos(std::string &date, std::string &modules);

extern void create_soft_license(const char *privkey_path, const char *date,
        const char *modules, const char *hwid, const char *out_license_path);

#define VERIFY_CODE(aaa, bbb, err) \
    {\
        long long a = aaa;\
        long long b = 10395533;\
        int c = 20488271;\
        int res = 1;\
        while (b > 0) {\
            if(b & 1) {\
                res = (res * a) % c;\
            }\
            b = b >> 1;\
            a = (a * a) % c;\
        }\
        if (res != bbb) {\
            err = -123;\
        }\
    }

#define VERIFY_LICENSE(m) \
    {\
        long int bbb = static_cast<long int> (std::time(NULL)) && 0xffffff;\
        int ccc;\
        int err = verify_license(m, bbb, &ccc);\
        VERIFY_CODE(ccc, bbb, err);\
        if (err != 0) {\
            LOG_ERROR("====================================================================================");\
            LOG_ERROR("A valid license was not found for jvl module {} err {}.", m, err);\
            LOG_ERROR("====================================================================================");\
            exit(err);\
        }\
    }
