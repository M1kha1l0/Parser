#pragma once
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace nargparse {

    class ArgumentParser;

    enum mod {
        kNargsOptional,
        kNargsZeroOrMore,
        kNargsRequired,
        kNargsOneOrMore
    };

    namespace detail {

        struct Flag {
            char *short_key_ = nullptr;
            char *long_key_ = nullptr;
            char *name_ = nullptr;
            bool *value_;

            Flag(bool* value, const char *short_key, const char *long_key, const char *name, bool default_val = false) {
                short_key_ = AllocateAndCopy(short_key);
                long_key_ = AllocateAndCopy(long_key);
                name_ = AllocateAndCopy(name);
                value_ = value;
                *value_ = default_val;
            }

            void FreeFlag() {
                free(short_key_);
                free(long_key_);
                free(name_);
            }
        };

        struct Argument {
            char *short_key = nullptr;
            char *long_key = nullptr;
            char *name = nullptr;
            nargparse::mod modificator;
            char *note = nullptr;

            enum {kInt, kFloat, kStr} type;
            union {
                struct IntData {
                    int *value = nullptr;
                    int *vals = nullptr;
                    bool(*separator)(const int &) = nullptr;
                } int_data;

                struct FloatData {
                    float *value = nullptr;
                    float *vals = nullptr;
                    bool(*separator)(const float &) = nullptr;
                } float_data;

                struct StringData {
                    char *value = nullptr;
                    char **vals = nullptr;
                    bool(*separator)(const char* const&) = nullptr;
                } str_data;
            } data;
            size_t size_of_vals = 0;
        };

        char* AllocateAndCopy(const char* string) {
            if(string == nullptr) return nullptr;

            size_t lenght = strlen(string);
            char *ptr = (char*)malloc(lenght * sizeof(char) + 1);
            if(!ptr) {
                fprintf(stderr, "In function AllocateAndCopy: cannot allocate memory\n");
                return nullptr;
            }
            strcpy(ptr, string); 
            return ptr;
        }

        int IsArgument(const char string[]) {
            if(!string) return 0;
            if(string[0] == '-' && string[1] == '-') return 1;
            if(string[0] == '-' && strlen(string) == 2) return -1;
            return 0;
        }

    } // namespace detail

    class ArgumentParser {
        private:
            char *name;

            uint16_t flag_counts;
            detail::Flag *flags;

            uint16_t arg_counts;
            detail::Argument *args;

            uint16_t pos_arg_counts;
            detail::Argument *pos_args;

            size_t max_buff_size;
        
        public:
            ArgumentParser(const char* name, size_t max_buff_size = std::numeric_limits<size_t>::max()) {
                this->name = detail::AllocateAndCopy(name);
                this->max_buff_size = max_buff_size;
            }

            ~ArgumentParser() {
                for(int i = 0;i < flag_counts;i++) {
                    flags[i].FreeFlag();
                }
                free(flags);
            }

    };
} // namespace nargparse