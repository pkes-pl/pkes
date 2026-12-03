#include <stdio.h>


__declspec(dllexport) void
check_three(long *full_three, short *exp_list, short *two_list, short *three_list,
            long len_ft, long el_size, long two_size) {
    int counter;
    int was_1;
    int was_2;
    int was_3;
    int counter_1;
    int counter_2;
    int counter_3;
    int was_in_ft;
    int tl_counter = 0;

    for (int i = 0; i < len_ft; i++) {
        counter = 0;
        for (int j = 0; j < el_size; j++) {
            if (exp_list[j * 7 + 3] == full_three[i * 15 + 0] &&
                exp_list[j * 7 + 4] == full_three[i * 15 + 1]) {
                full_three[j * 15 + 3 + exp_list[j * 7 + 0] * 2 + exp_list[j * 7 + 1]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 3] == full_three[i * 15 + 0] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 1]) {
                full_three[i * 15 + 3 + exp_list[j * 7 + 0] * 2 + exp_list[j * 7 + 2]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 4] == full_three[i * 15 + 0] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 1]) {
                full_three[i * 15 + 3 + exp_list[j * 7 + 1] * 2 + exp_list[j * 7 + 2]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 3] == full_three[i * 15 + 0] &&
                exp_list[j * 7 + 4] == full_three[i * 15 + 2]) {
                full_three[i * 15 + 3 + 4 + exp_list[j * 7 + 0] * 2 + exp_list[j * 7 + 1]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 3] == full_three[i * 15 + 0] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 2]) {
                full_three[i * 15 + 3 + 4 + exp_list[j * 7 + 0] * 2 + exp_list[j * 7 + 2]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 4] == full_three[i * 15 + 0] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 2]) {
                full_three[i * 15 + 3 + 4 + exp_list[j * 7 + 1] * 2 + exp_list[j * 7 + 2]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 3] == full_three[i * 15 + 1] &&
                exp_list[j * 7 + 4] == full_three[i * 15 + 2]) {
                full_three[i * 15 + 3 + 8 + exp_list[j * 7 + 0] * 2 + exp_list[j * 7 + 1]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 3] == full_three[i * 15 + 1] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 2]) {
                full_three[i * 15 + 3 + 8 + exp_list[j * 7 + 0] * 2 + exp_list[j * 7 + 2]] += 1;
                counter += 1;
            }
            if (exp_list[j * 7 + 4] == full_three[i * 15 + 1] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 2]) {
                full_three[i * 15 + 3 + 8 + exp_list[j * 7 + 1] * 2 + exp_list[j * 7 + 2]] += 1;
                counter += 1;
            }
        }
        counter = 0;
        for (int j = 0; j < 12; j++) {
            if (full_three[i * 15 + 3 + j] > 0) {
                counter += 1;
            }
        }
        if (counter > 3) {
            printf("%ld %ld %ld - %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n",
                   full_three[i * 15], full_three[i * 15 + 1], full_three[i * 15 + 2],
                   full_three[i * 15 + 3], full_three[i * 15 + 4], full_three[i * 15 + 5],
                   full_three[i * 15 + 6], full_three[i * 15 + 7], full_three[i * 15 + 8],
                   full_three[i * 15 + 9], full_three[i * 15 + 10], full_three[i * 15 + 11],
                   full_three[i * 15 + 12], full_three[i * 15 + 13], full_three[i * 15 + 14]);

            was_1 = 0;
            was_2 = 0;
            was_3 = 0;
            for (int j = 0; j < 1000; j++) {
                if (two_list[j * 3 + 1] == 0) {
                    if (was_1 == 0) {
                        two_list[j * 3] = full_three[i * 15];
                        two_list[j * 3 + 1] = full_three[i * 15 + 1];
                        two_list[j * 3 + 2] = 1;
                        was_1 = 1;
                    } else if (was_2 == 0) {
                        two_list[j * 3] = full_three[i * 15];
                        two_list[j * 3 + 1] = full_three[i * 15 + 2];
                        two_list[j * 3 + 2] = 1;
                        was_2 = 1;
                    } else if (was_3 == 0) {
                        two_list[j * 3] = full_three[i * 15 + 1];
                        two_list[j * 3 + 1] = full_three[i * 15 + 2];
                        two_list[j * 3 + 2] = 1;
                        was_3 = 1;
                    } else {
                        break;
                    }
                } else {
                    if (two_list[j * 3] == full_three[i * 15] &&
                        two_list[j * 3 + 1] == full_three[i * 15 + 1]) {
                        two_list[j * 3 + 2]++;
                        was_1 = 1;
                    }
                    if (two_list[j * 3] == full_three[i * 15] &&
                        two_list[j * 3 + 1] == full_three[i * 15 + 2]) {
                        two_list[j * 3 + 2]++;
                        was_2 = 1;
                    }
                    if (two_list[j * 3] == full_three[i * 15 + 1] &&
                        two_list[j * 3 + 1] == full_three[i * 15 + 2]) {
                        two_list[j * 3 + 2]++;
                        was_3 = 1;
                    }
                }
            }
        }
    }

    for (int i = 0; i < len_ft; i++) {
        was_in_ft = 0;
        for (int j = 0; j < el_size; j++) {
            if (exp_list[j * 7 + 3] == full_three[i * 15] &&
                exp_list[j * 7 + 4] == full_three[i * 15 + 1] &&
                exp_list[j * 7 + 5] == full_three[i * 15 + 2]) {
                    was_in_ft = 1;
                    break;
            }
        }
        if (was_in_ft == 1) {
            continue;
        }
        counter = 0;
        counter_1 = 0;
        counter_2 = 0;
        counter_3 = 0;
        for (int j = 0; j < 1000; j++) {
            if (two_list[j * 3 + 1] == 0) {
                break;
            }
            if (two_list[j * 3] == full_three[i * 15] &&
                two_list[j * 3 + 1] == full_three[i * 15 + 1]) {
                    counter += 1;
                    counter_1 += 1;
            }
            if (two_list[j * 3] == full_three[i * 15] &&
                two_list[j * 3 + 1] == full_three[i * 15 + 2]) {
                    counter += 1;
                    counter_2 += 1;
            }
            if (two_list[j * 3] == full_three[i * 15 + 1] &&
                two_list[j * 3 + 1] == full_three[i * 15 + 2]) {
                    counter += 1;
                    counter_3 += 1;
            }
        }
        if (counter_1 > 0 && counter_2 > 0 && counter_3 > 0) {
            printf("Full %ld %ld %ld - %ld %ld %ld : %ld\n",
                   full_three[i * 15], full_three[i * 15 + 1], full_three[i * 15 + 2],
                   counter_1, counter_2, counter_3, counter);
            three_list[tl_counter * 3] = full_three[i * 15];
            three_list[tl_counter * 3 + 1] = full_three[i * 15 + 1];
            three_list[tl_counter * 3 + 2] = full_three[i * 15 + 2];
            tl_counter += 1;
        } else if (counter > 2) {
            printf("Part %ld %ld %ld - %ld %ld %ld : %ld\n",
                   full_three[i * 15], full_three[i * 15 + 1], full_three[i * 15 + 2],
                   counter_1, counter_2, counter_3, counter);
        }
    }
}


__declspec(dllexport) void
check_four(short *exp_list, short *three_list, short *four_list, short *four_possible,
            long el_size, long list_size) {
    short four[4];
    short two[2];
    short two_values[2];
    short counter_o[16];
    short one_key[16];
    short one_val[16];
    short one_key_rem;
    short one_val_rem;
    short counter_d;
    int was_key_in;
    int counter;
    int fl_counter = 0;
    for (int i = 0; i < list_size; i++) {
        if (three_list[i * 3] == -1) {
            break;
        }
        for (int j = 0; j < 200; j++) {
            if (three_list[i * 3] == j || three_list[i * 3 + 1] == j || three_list[i * 3 + 2] == j) {
                continue;
            }
            if (j < three_list[i * 3]) {
                four[0] = j;
                four[1] = three_list[i * 3];
                four[2] = three_list[i * 3 + 1];
                four[3] = three_list[i * 3 + 2];
            } else if (j < three_list[i * 3 + 1]) {
                four[0] = three_list[i * 3];
                four[1] = j;
                four[2] = three_list[i * 3 + 1];
                four[3] = three_list[i * 3 + 2];
            } else if (j < three_list[i * 3 + 2]) {
                four[0] = three_list[i * 3];
                four[1] = three_list[i * 3 + 1];
                four[2] = j;
                four[3] = three_list[i * 3 + 2];
            } else {
                four[0] = three_list[i * 3];
                four[1] = three_list[i * 3 + 1];
                four[2] = three_list[i * 3 + 2];
                four[3] = j;
            }
           // printf("%ld, %ld, %ld %ld\n", four[0], four[1], four[2], four[3]);
            counter = 0;
            counter_d = 0;
            for (int o = 0; o < 16; o++) {
                for (int z = 0; z < 16; z++) {
                    one_key[z] = -1;
                    one_val[z] = -1;
                }
                counter_o[o] = 0;
                for (int p = 0; p < el_size; p++) {
                    for (int k = 0; k < 3; k++) {
                        if (k == 0) {
                            two[0] = exp_list[p * 7 + 3];
                            two[1] = exp_list[p * 7 + 4];
                            two_values[0] = exp_list[p * 7];
                            two_values[1] = exp_list[p * 7 + 1];
                            one_key_rem = exp_list[p * 7 + 5];
                            one_val_rem = exp_list[p * 7 + 2];
                        } else if (k == 1) {
                            two[0] = exp_list[p * 7 + 3];
                            two[1] = exp_list[p * 7 + 5];
                            two_values[0] = exp_list[p * 7];
                            two_values[1] = exp_list[p * 7 + 2];
                            one_key_rem = exp_list[p * 7 + 4];
                            one_val_rem = exp_list[p * 7 + 1];
                        } else {
                            two[0] = exp_list[p * 7 + 4];
                            two[1] = exp_list[p * 7 + 5];
                            two_values[0] = exp_list[p * 7 + 1];
                            two_values[1] = exp_list[p * 7 + 2];
                            one_key_rem = exp_list[p * 7 + 3];
                            one_val_rem = exp_list[p * 7 + 0];
                        }
                        for (int r = 0; r < 3; r++) {
                            for (int s = r + 1; s < 4; s++) {
                                if (four[r] == two[0] && four[s] == two[1] &&
                                    four_possible[o * 4 + r] == two_values[0] &&
                                    four_possible[o * 4 + s] == two_values[1]) {
                                    was_key_in = 0;
                                    for (int z = 0; z < 16; z++) {
                                        if (one_key[z] < 0) {
                                            one_key[z] = one_key_rem;
                                            one_val[z] = one_val_rem;
                                            break;
                                        }
                                        if (one_key[z] == one_key_rem && one_val[z] == one_val_rem) {
                                            was_key_in = 1;
                                        }
                                    }
                                    if (was_key_in == 0) {
                                        counter_o[o]++;
                                    }
                                }
                            }
                        }
                    }
                }
                if (counter_o[o] > 0) {
                    counter += 1;
                }
                if (counter_o[o] > 1) {
                    counter_d += 1;
                }
            }
            if (counter > 13 && counter_d > 7) {
                printf("%ld %ld %ld %ld -", four[0], four[1], four[2], four[3]);
                for (int o = 0; o < 16; o++) {
                    printf(" %ld", counter_o[o]);
                }
                printf(" : %ld\n", counter);
                four_list[fl_counter * 4] = four[0];
                four_list[fl_counter * 4 + 1] = four[1];
                four_list[fl_counter * 4 + 2] = four[2];
                four_list[fl_counter * 4 +  3] = four[3];
                fl_counter += 1;
            }
        }
    }
}


__declspec(dllexport) void
check_five(short *exp_list, short *four_list, short *five_list, short *five_possible,
            long el_size, long list_size) {
    short five[5];
    short two[2];
    short two_values[2];
    short counter_o[32];
    short one_key[16];
    short one_val[16];
    short one_key_rem;
    short one_val_rem;
    int was_key_in;
    int counter;
    int fl_counter = 0;
    for (int i = 0; i < list_size; i++) {
        printf("I %ld\n", i);
        if (four_list[i * 4] == -1) {
            break;
        }
        for (int j = 0; j < 200; j++) {
            if (four_list[i * 4] == j || four_list[i * 4 + 1] == j || four_list[i * 4 + 2] == j || four_list[i * 4 + 3] == j) {
                continue;
            }
            if (j < four_list[i * 4]) {
                five[0] = j;
                five[1] = four_list[i * 4];
                five[2] = four_list[i * 4 + 1];
                five[3] = four_list[i * 4 + 2];
                five[4] = four_list[i * 4 + 3];
            } else if (j < four_list[i * 4 + 1]) {
                five[0] = four_list[i * 4];
                five[1] = j;
                five[2] = four_list[i * 4 + 1];
                five[3] = four_list[i * 4 + 2];
                five[4] = four_list[i * 4 + 3];
            } else if (j < four_list[i * 4 + 2]) {
                five[0] = four_list[i * 4];
                five[1] = four_list[i * 4 + 1];
                five[2] = j;
                five[3] = four_list[i * 4 + 2];
                five[4] = four_list[i * 4 + 3];
            } else if (j < four_list[i * 4 + 3]) {
                five[0] = four_list[i * 4];
                five[1] = four_list[i * 4 + 1];
                five[2] = four_list[i * 4 + 2];
                five[3] = j;
                five[4] = four_list[i * 4 + 3];
            } else {
                five[0] = four_list[i * 4];
                five[1] = four_list[i * 4 + 1];
                five[2] = four_list[i * 4 + 2];
                five[3] = four_list[i * 4 + 3];
                five[4] = j;
            }
            //printf("%ld, %ld, %ld %ld %ld\n", five[0], five[1], five[2], five[3], five[4]);
            counter = 0;
            for (int o = 0; o < 32; o++) {
                counter_o[o] = 0;
                for (int z = 0; z < 16; z++) {
                    one_key[z] = -1;
                    one_val[z] = -1;
                }
                for (int p = 0; p < el_size; p++) {
                    for (int k = 0; k < 3; k++) {
                        if (k == 0) {
                            two[0] = exp_list[p * 7 + 3];
                            two[1] = exp_list[p * 7 + 4];
                            two_values[0] = exp_list[p * 7];
                            two_values[1] = exp_list[p * 7 + 1];
                            one_key_rem = exp_list[p * 7 + 5];
                            one_val_rem = exp_list[p * 7 + 2];
                        } else if (k == 1) {
                            two[0] = exp_list[p * 7 + 3];
                            two[1] = exp_list[p * 7 + 5];
                            two_values[0] = exp_list[p * 7];
                            two_values[1] = exp_list[p * 7 + 2];
                            one_key_rem = exp_list[p * 7 + 4];
                            one_val_rem = exp_list[p * 7 + 1];
                        } else {
                            two[0] = exp_list[p * 7 + 4];
                            two[1] = exp_list[p * 7 + 5];
                            two_values[0] = exp_list[p * 7 + 1];
                            two_values[1] = exp_list[p * 7 + 2];
                            one_key_rem = exp_list[p * 7 + 3];
                            one_val_rem = exp_list[p * 7 + 0];
                        }
                        for (int r = 0; r < 4; r++) {
                            for (int s = r + 1; s < 5; s++) {
                                if (five[r] == two[0] && five[s] == two[1] &&
                                    five_possible[o * 5 + r] == two_values[0] &&
                                    five_possible[o * 5 + s] == two_values[1]) {
                                    was_key_in = 0;
                                    for (int z = 0; z < 16; z++) {
                                        if (one_key[z] < 0) {
                                            one_key[z] = one_key_rem;
                                            one_val[z] = one_val_rem;
                                            break;
                                        }
                                        if (one_key[z] == one_key_rem && one_val[z] == one_val_rem) {
                                            was_key_in = 1;
                                        }
                                    }
                                    if (was_key_in == 0) {
                                        counter_o[o]++;
                                    }
                                }
                            }
                        }
                    }
                }
                if (counter_o[o] > 1) {
                    counter += 1;
                }
            }
            if (counter > 29) {
                printf("%ld %ld %ld %ld %ld -", five[0], five[1], five[2], five[3], five[4]);
                for (int o = 0; o < 32; o++) {
                    printf(" %ld", counter_o[o]);
                }
                printf(" : %ld\n", counter);
                five_list[fl_counter * 5] = five[0];
                five_list[fl_counter * 5 + 1] = five[1];
                five_list[fl_counter * 5 + 2] = five[2];
                five_list[fl_counter * 5 + 3] = five[3];
                five_list[fl_counter * 5 + 4] = five[4];
                fl_counter += 1;
            }
        }
    }
}


__declspec(dllexport) long
check_number(short *exp_list, short *pre_list, short *post_list,
             short *possible_list, short *candidate, short *counter_possible,
             short *expected_counter_double, short *best_counter_double,
             long el_size, long list_size, long len_fk,
             long pre_arg_size, long post_arg_size, long possible_counter) {
    short two[2];
    short two_values[2];
    short one_key[len_fk];
    short one_val[len_fk];
    short counter_double[21];
    short possible_list_tmp[post_arg_size];
    short one_key_rem;
    short one_val_rem;
    int was_key_in;
    int is_j_in;
    int is_j_set;
    int is_j_d;
    int is_in_post_list;
    int index_j;
    int cur_a = 0;
    int pl_counter = 0;
    int counter_a;
    int best_candidate_index = 0;
    int better_counter = 0;
    int better_counter_300 = 0;

    for (int o = 0; o < 21; o++) {
        best_counter_double[o] = 0;
    }

    for (int i = 0; i < list_size; i++) {
        printf("I %ld\n", i);
        if (pre_list[i * pre_arg_size] == -1) {
            break;
        }

            //counter_a++;
        for (int j = 0; j < len_fk; j++) {
            is_j_in = 0;
            for (int a = 0; a < pre_arg_size; a++) {
                if (pre_list[i * pre_arg_size + a] == j) {
                    is_j_in = 1;
                }
            }
            if (is_j_in == 1) {
                continue;
            }
            cur_a = 0;
            for (int a = 0; a < pre_arg_size; a++) {
                if (pre_list[i * pre_arg_size + a] < j) {
                    candidate[a] = pre_list[i * pre_arg_size + a];
                    cur_a = a + 1;
                } else {
                    break;
                }
            }
            candidate[cur_a] = j;
            for (int a = 0; a < pre_arg_size; a++) {
                if (pre_list[i * pre_arg_size + a] > j) {
                    candidate[a + 1] = pre_list[i * pre_arg_size + a];
                }
            }
            //printf("%ld, %ld, %ld %ld\n", four[0], four[1], four[2], four[3]);
            for (int z = 0; z < 21; z++) {
                counter_double[z] = 0;
            }
            //printf("El size %ld %ld %ld\n", el_size, post_arg_size, possible_counter);
            for (int o = 0; o < possible_counter; o++) {
                cur_a = 0;
                for (int a = 0; a < pre_arg_size; a++) {
                    if (pre_list[i * pre_arg_size + a] < j) {
                        possible_list_tmp[a] = possible_list[o * post_arg_size + a];
                        cur_a = a + 1;
                    } else {
                        break;
                    }
                }
                possible_list_tmp[cur_a] = possible_list[o * post_arg_size + pre_arg_size];
                for (int a = 0; a < pre_arg_size; a++) {
                    if (pre_list[i * pre_arg_size + a] > j) {
                        possible_list_tmp[a + 1] = possible_list[o * post_arg_size + a];
                    }
                }
                counter_possible[o] = 0;
                for (int z = 0; z < len_fk; z++) {
                    one_key[z] = -1;
                    one_val[z] = -1;
                }
                for (int p = 0; p < el_size; p++) {
                    if (exp_list[p * 7 + 6] == 1) {
                        two[0] = exp_list[p * 7 + 3];
                        two_values[0] = exp_list[p * 7];

                        was_key_in = 0;
                        for (int r = 0; r < post_arg_size; r++) {
                            if (candidate[r] == two[0] &&
                                possible_list_tmp[r] == two_values[0]) {
                                counter_possible[o] += 100;
                                was_key_in = 2;
                                break;
                            } else if (candidate[r] == two[0] &&
                                possible_list_tmp[r] != two_values[0]) {
                                was_key_in = 1;
                                break;
                            }
                        }
                        if (was_key_in == 0) {
//                             if (j == 237) {
//                                 printf("%ld %ld\n", one_key_rem, one_val_rem);
//                                 printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
//                                 exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
//                                 exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
//                             }
                            counter_possible[o]++;
                        }
                    } else if (exp_list[p * 7 + 6] == 2) {
                        for (int k = 0; k < 2; k++) {
                            if (k == 0) {
                                two[0] = exp_list[p * 7 + 3];
                                two_values[0] = exp_list[p * 7];
                                one_key_rem = exp_list[p * 7 + 4];
                                one_val_rem = exp_list[p * 7 + 1];
                            } else {
                                two[0] = exp_list[p * 7 + 4];
                                two_values[0] = exp_list[p * 7 + 1];
                                one_key_rem = exp_list[p * 7 + 3];
                                one_val_rem = exp_list[p * 7];
                            }

                            for (int r = 0; r < post_arg_size; r++) {
                                if (candidate[r] == two[0] &&
                                    possible_list_tmp[r] == two_values[0]) {
                                    was_key_in = 0;
                                    for (int z = 0; z < len_fk; z++) {
                                        if (one_key[z] < 0) {
                                            one_key[z] = one_key_rem;
                                            one_val[z] = one_val_rem;
                                            break;
                                        }
                                        if (one_key[z] == one_key_rem && one_val[z] == one_val_rem) {
                                            was_key_in = 1;
                                            break;
                                        }
                                    }
                                    for (int z = 0; z < post_arg_size; z++) {
                                        if (candidate[z] == one_key_rem &&
                                            possible_list_tmp[z] != one_val_rem) {
                                            was_key_in = 1;
                                        }
                                        if (candidate[z] == one_key_rem &&
                                            possible_list_tmp[z] == one_val_rem) {
                                            counter_possible[o] += 100;
                                        }
                                    }
                                    if (was_key_in == 0) {
//                                         if (j == 237) {
//                                             printf("%ld %ld\n", one_key_rem, one_val_rem);
//                                             printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
//                                             exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
//                                             exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
//                                         }
                                        counter_possible[o]++;
                                    }
                                }
                            }
                        }
                    } else {
                        for (int k = 0; k < 3; k++) {
                            //printf("K: %ld\n", k);
                            if (k == 0) {
                                two[0] = exp_list[p * 7 + 3];
                                two[1] = exp_list[p * 7 + 4];
                                two_values[0] = exp_list[p * 7];
                                two_values[1] = exp_list[p * 7 + 1];
                                one_key_rem = exp_list[p * 7 + 5];
                                one_val_rem = exp_list[p * 7 + 2];
                            } else if (k == 1) {
                                two[0] = exp_list[p * 7 + 3];
                                two[1] = exp_list[p * 7 + 5];
                                two_values[0] = exp_list[p * 7];
                                two_values[1] = exp_list[p * 7 + 2];
                                one_key_rem = exp_list[p * 7 + 4];
                                one_val_rem = exp_list[p * 7 + 1];
                            } else {
                                two[0] = exp_list[p * 7 + 4];
                                two[1] = exp_list[p * 7 + 5];
                                two_values[0] = exp_list[p * 7 + 1];
                                two_values[1] = exp_list[p * 7 + 2];
                                one_key_rem = exp_list[p * 7 + 3];
                                one_val_rem = exp_list[p * 7 + 0];
                            }
                            if (i == 5) {
                                    printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
                                exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
                                exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
                            }
    //                         if (k == 0) {
    //                             if (candidate[pre_arg_size] == 45) {
    //                                 printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
    //                             exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
    //                             exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
    //                             }
    //                         }
                            //printf("%ld %ld ")
                            for (int r = 0; r < post_arg_size - 1; r++) {
                                for (int s = r + 1; s < post_arg_size; s++) {
                                    if (candidate[r] == two[0] && candidate[s] == two[1] &&
                                        possible_list_tmp[r] == two_values[0] &&
                                        possible_list_tmp[s] == two_values[1]) {
    //                                     if (candidate[pre_arg_size] == 45)  {
    //                                         printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
    //                                         exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
    //                                         exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
    //                                         printf("%ld, %ld\n", one_key_rem, one_val_rem);
    //                                     }
                                        was_key_in = 0;
//                                         for (int z = 0; z < len_fk; z++) {
//                                             if (one_key[z] < 0) {
//                                                 one_key[z] = one_key_rem;
//                                                 one_val[z] = one_val_rem;
//                                                 break;
//                                             }
//                                             if (one_key[z] == one_key_rem && one_val[z] == one_val_rem) {
//                                                 was_key_in = 1;
//                                                 break;
//                                             }
//                                             if (one_key[z] == one_key_rem && one_val[z] != one_val_rem) {
//                                                 counter_possible[o] += 100;
//                                                 break;
//                                             }
//                                         }
                                        for (int z = 0; z < post_arg_size; z++) {
                                            if (candidate[z] == one_key_rem &&
                                                possible_list_tmp[z] != one_val_rem) {
                                                was_key_in = 1;
                                            }
                                            if (candidate[z] == one_key_rem &&
                                                possible_list_tmp[z] == one_val_rem) {
                                                counter_possible[o] += 100;
//                                                 printf("t%ld t%ld 100o%ld - %ld %ld %ld\n", two[0], two[1], one_key_rem,
//                                                        two_values[0], two_values[1], one_val_rem);
                                            }
                                        }
                                        if (was_key_in == 0) {
    //                                         if (post_arg_size == 7) {
    //                                             printf("t%ld t%ld o%ld - %ld %ld %ld\n", two[0], two[1], one_key_rem,
    //                                                 two_values[0], two_values[1], one_val_rem);
    //                                         }
                                            //printf("%ld %ld\n", one_key_rem, one_val_rem);
//                                             if (j == 237) {
//                                                 printf("%ld %ld\n", one_key_rem, one_val_rem);
//                                                 printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
//                                                 exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
//                                                 exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
//                                             }
                                            counter_possible[o]++;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                for (int z = 0; z < 20; z++) {
                    if (counter_possible[o] > z) {
                        counter_double[z] += 1;
                    }
                }
                if (counter_possible[o] > 100) {
                    counter_double[20]++;
                }
            }
            is_j_d = 0;
            for (int z = 0; z < 20; z++) {
                if (expected_counter_double[z] > counter_double[z]) {
                    is_j_d = 1;
                }
            }
            for (int d = 0; d < list_size; d++) {
                if (pl_counter == 0) {
                    break;
                }
                if (post_list[d * post_arg_size] == -1) {
                    break;
                }
                is_in_post_list = 0;
                for (int e = 0; e < post_arg_size; e++) {
                    if (post_list[d * post_arg_size + e] != candidate[e]) {
                        is_in_post_list = 1;
                    }
                }
                if (is_in_post_list == 0) {
                    is_j_d = 1;
                }
            }
            if (is_j_d == 0) {
                better_counter = 0;
                better_counter_300 = 0;
                if (best_counter_double[20] < counter_double[20]) {
                    //better_counter_300 = 1;
                    better_counter_300 = 1;
                }
                if (best_counter_double[20] == counter_double[20]) {
                    //better_counter_300 = 1;
                    better_counter++;
                }
// //                 if (best_counter_double[20] < counter_double[20]) {
// //                     //better_counter_300 = 1;
// //                     better_counter += 2;
// //                 }
//                 if (best_counter_double[20] == 2) {
//                     //better_counter_300 = 1;
//                     better_counter += 2;
//                 }
                for (int o = 0; o < 20; o++) {
                    if (counter_double[o] == 2 && best_counter_double[o] < counter_double[o]) {
                        better_counter++;
                    }
                }
//                 for (int o = 0; o < post_arg_size; o++) {
//                     printf("%ld ", candidate[o]);
//                 }
//                 printf("- ");
//                 for (int o = 0; o < possible_counter; o++) {
//                     printf(" %ld", counter_possible[o]);
//                 }
//                 for (int z = 0; z < 10; z++) {
//                     printf(" %ld-%ld", z+1, counter_double[z]);
//                 }
//                 printf("\n");
                for (int o = 0; o < post_arg_size; o++) {
                    post_list[pl_counter * post_arg_size + o] = candidate[o];
                }
                //if (better_counter_300 == 1 && better_counter > 0 || better_counter > 1) {
                if (better_counter > 1 || better_counter_300 == 1) {
                    best_candidate_index = pl_counter;
                    for (int o = 0; o < 21; o++) {
                        best_counter_double[o] = counter_double[o];
                    }
                }
                pl_counter += 1;
            }
        }
    }

//     for (int o = 0; o < post_arg_size; o++) {
//         printf("%ld ", post_list[best_candidate_index * post_arg_size + o]);
//     }
//     printf("-");
//     for (int z = 0; z < 20; z++) {
//         printf(" %ld-%ld", z+1, best_counter_double[z]);
//     }
//     printf(" %ld-%ld", 300, best_counter_double[20]);
//     printf("\n");
    printf("BCI %ld\n", best_candidate_index);

    return best_candidate_index;
}



__declspec(dllexport) long
check_number_one(short *exp_list, short *pre_list, short *post_list,
                 short *possible_list, short *candidate, short *counter_possible,
                 short *expected_counter_double, short *best_counter_double,
                 long el_size, long list_size, long len_fk,
                 long pre_arg_size, long post_arg_size, long possible_counter) {
    short two[2];
    short two_values[2];
    short two_key_1[len_fk];
    short two_key_2[len_fk];
    short two_val_1[len_fk];
    short two_val_2[len_fk];
    short counter_double[201];
    short possible_list_tmp[post_arg_size];
    short one_key_rem;
    short one_val_rem;
    int was_key_in;
    int is_j_in;
    int is_j_set;
    int is_j_d;
    int is_in_post_list;
    int index_j;
    int cur_a = 0;
    int pl_counter = 0;
    int counter_a;
    int best_candidate_index = 0;
    int better_counter = 0;
    int better_counter_300 = 0;

    for (int o = 0; o < 21; o++) {
        best_counter_double[o] = 0;
    }

    for (int i = 0; i < list_size; i++) {
        printf("I %ld\n", i);
        if (pre_list[i * pre_arg_size] == -1) {
            break;
        }

            //counter_a++;
        for (int j = 0; j < len_fk; j++) {
            is_j_in = 0;
            for (int a = 0; a < pre_arg_size; a++) {
                if (pre_list[i * pre_arg_size + a] == j) {
                    is_j_in = 1;
                }
            }
            if (is_j_in == 1) {
                continue;
            }
            cur_a = 0;
            for (int a = 0; a < pre_arg_size; a++) {
                if (pre_list[i * pre_arg_size + a] < j) {
                    candidate[a] = pre_list[i * pre_arg_size + a];
                    cur_a = a + 1;
                } else {
                    break;
                }
            }
            candidate[cur_a] = j;
            for (int a = 0; a < pre_arg_size; a++) {
                if (pre_list[i * pre_arg_size + a] > j) {
                    candidate[a + 1] = pre_list[i * pre_arg_size + a];
                }
            }
            //printf("%ld, %ld, %ld %ld\n", four[0], four[1], four[2], four[3]);
            for (int z = 0; z < 201; z++) {
                counter_double[z] = 0;
            }
            //printf("El size %ld %ld %ld\n", el_size, post_arg_size, possible_counter);
            for (int o = 0; o < possible_counter; o++) {
                cur_a = 0;
                for (int a = 0; a < pre_arg_size; a++) {
                    if (pre_list[i * pre_arg_size + a] < j) {
                        possible_list_tmp[a] = possible_list[o * post_arg_size + a];
                        cur_a = a + 1;
                    } else {
                        break;
                    }
                }
                possible_list_tmp[cur_a] = possible_list[o * post_arg_size + pre_arg_size];
                for (int a = 0; a < pre_arg_size; a++) {
                    if (pre_list[i * pre_arg_size + a] > j) {
                        possible_list_tmp[a + 1] = possible_list[o * post_arg_size + a];
                    }
                }
                counter_possible[o] = 0;
                for (int z = 0; z < len_fk; z++) {
                    two_key_1[z] = -1;
                    two_key_2[z] = -1;
                    two_val_1[z] = -1;
                    two_val_2[z] = -1;
                }
                for (int p = 0; p < el_size; p++) {
                    if (exp_list[p * 7 + 6] == 1) {
                        two[0] = exp_list[p * 7 + 3];
                        two_values[0] = exp_list[p * 7];

                        for (int r = 0; r < post_arg_size; r++) {
                            if (candidate[r] == two[0] &&
                                possible_list_tmp[r] == two_values[0]) {
                                counter_possible[o] += 300;
                                break;
                            } else if (candidate[r] == two[0] &&
                                possible_list_tmp[r] != two_values[0]) {
                                break;
                            }
                        }
                    } else if (exp_list[p * 7 + 6] == 2) {
                        two[0] = exp_list[p * 7 + 3];
                        two[1] = exp_list[p * 7 + 4];
                        two_values[0] = exp_list[p * 7];
                        two_values[1] = exp_list[p * 7 + 1];

                        was_key_in = 0;
                        for (int r = 0; r < post_arg_size; r++) {
                            if (candidate[r] == two[0] ||
                                candidate[r] == two[1]) {
                                was_key_in = 1;
                                break;
                            }
                        }
                        if (was_key_in == 0) {
                            for (int z = 0; z < len_fk; z++) {
                                 if (two_key_1[z] < 0) {
                                    two_key_1[z] = two[0];
                                    two_key_2[z] = two[1];
                                    two_val_1[z] = two_values[0];
                                    two_val_2[z] = two_values[1];
                                    break;
                                }
                                if (two_key_1[z] == two[0] && two_val_1[z] == two_values[0] &&
                                    two_key_2[z] == two[1] && two_val_2[z] == two_values[1]) {
                                    was_key_in = 1;
                                    break;
                                }
                            }
                        }
                        if (was_key_in == 0) {
                             counter_possible[o]++;
                        }
                    } else {
                        for (int k = 0; k < 3; k++) {
                            //printf("K: %ld\n", k);
                            if (k == 0) {
                                two[0] = exp_list[p * 7 + 3];
                                two[1] = exp_list[p * 7 + 4];
                                two_values[0] = exp_list[p * 7];
                                two_values[1] = exp_list[p * 7 + 1];
                                one_key_rem = exp_list[p * 7 + 5];
                                one_val_rem = exp_list[p * 7 + 2];
                            } else if (k == 1) {
                                two[0] = exp_list[p * 7 + 3];
                                two[1] = exp_list[p * 7 + 5];
                                two_values[0] = exp_list[p * 7];
                                two_values[1] = exp_list[p * 7 + 2];
                                one_key_rem = exp_list[p * 7 + 4];
                                one_val_rem = exp_list[p * 7 + 1];
                            } else {
                                two[0] = exp_list[p * 7 + 4];
                                two[1] = exp_list[p * 7 + 5];
                                two_values[0] = exp_list[p * 7 + 1];
                                two_values[1] = exp_list[p * 7 + 2];
                                one_key_rem = exp_list[p * 7 + 3];
                                one_val_rem = exp_list[p * 7 + 0];
                            }
//                             if (i == 5) {
//                                     printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
//                                 exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
//                                 exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
//                             }
                            was_key_in = 0;
                            for (int r = 0; r < post_arg_size; r++) {
                                if (candidate[r] == one_key_rem &&
                                    possible_list_tmp[r] == one_val_rem) {
                                    was_key_in = 2;
                                }
                                if (two[0] == candidate[r]) {
                                    was_key_in = 1;
                                }
                                if (two[1] == candidate[r]) {
                                    was_key_in = 1;
                                }
                            }
                            if (was_key_in == 2) {
                                for (int z = 0; z < len_fk; z++) {
                                     if (two_key_1[z] < 0) {
                                        two_key_1[z] = two[0];
                                        two_key_2[z] = two[1];
                                        two_val_1[z] = two_values[0];
                                        two_val_2[z] = two_values[1];
                                        break;
                                    }
                                    if (two_key_1[z] == two[0] && two_val_1[z] == two_values[0] &&
                                        two_key_2[z] == two[1] && two_val_2[z] == two_values[1]) {
                                        was_key_in = 1;
                                        break;
                                    }
                                }
                                if (was_key_in == 2) {
                                    counter_possible[o]++;
                                }
                            }
                        }
                    }
                }
                for (int z = 0; z < 200; z++) {
                    if (counter_possible[o] > z) {
                        counter_double[z] += 1;
                    }
                }
                if (counter_possible[o] > 300) {
                    counter_double[200]++;
                }
            }
            //printf("COUNTER %ld %ld\n", counter_possible[0], counter_possible[1]);
            is_j_d = 0;
            for (int z = 0; z < 200; z++) {
                //printf("Z %ld - %ld\n", z, counter_double[z]);
                if (expected_counter_double[z] > counter_double[z]) {
                    is_j_d = 1;
                }
            }
            //printf("Is j d %ld\n", is_j_d);
            for (int d = 0; d < list_size; d++) {
                if (pl_counter == 0) {
                    break;
                }
                if (post_list[d * post_arg_size] == -1) {
                    break;
                }
                is_in_post_list = 0;
                for (int e = 0; e < post_arg_size; e++) {
                    if (post_list[d * post_arg_size + e] != candidate[e]) {
                        is_in_post_list = 1;
                    }
                }
                if (is_in_post_list == 0) {
                    is_j_d = 1;
                }
            }
            if (is_j_d == 0) {
                better_counter = 0;
                better_counter_300 = 0;
                if (best_counter_double[200] <= counter_double[200]) {
                    //better_counter_300 = 1;
                    //better_counter += 10;
                    better_counter_300 = 1;
                }
// //                 if (best_counter_double[20] < counter_double[20]) {
// //                     //better_counter_300 = 1;
// //                     better_counter += 2;
// //                 }
//                 if (best_counter_double[20] == 2) {
//                     //better_counter_300 = 1;
//                     better_counter += 2;
//                 }
                for (int o = 0; o < 200; o++) {
                    if (best_counter_double[o] < counter_double[o]) {
                        better_counter++;
                    }
                }
//                 for (int o = 0; o < post_arg_size; o++) {
//                     printf("%ld ", candidate[o]);
//                 }
//                 printf("- ");
//                 for (int o = 0; o < possible_counter; o++) {
//                     printf(" %ld", counter_possible[o]);
//                 }
//                 for (int z = 0; z < 10; z++) {
//                     printf(" %ld-%ld", z+1, counter_double[z]);
//                 }
//                 printf("\n");
                for (int o = 0; o < post_arg_size; o++) {
                    post_list[pl_counter * post_arg_size + o] = candidate[o];
                }
                //if (better_counter_300 == 1 && better_counter > 0 || better_counter > 1) {
                if (better_counter > 0 && better_counter_300 == 1 || better_counter > 1) {
                    best_candidate_index = pl_counter;
                    for (int o = 0; o < 201; o++) {
                        best_counter_double[o] = counter_double[o];
                    }
                }
                pl_counter += 1;
            }
        }
    }

    printf("BCI %ld\n", best_candidate_index);

    return best_candidate_index;
}


__declspec(dllexport) long
exclude_all_step(char *good_list_tmp, long gl_step, long *good_list_debug,
                 long gld_size, short *exp_list, long el_size)
{
    int j;
    int index_key;
    int vals_found = 0;
    int key_not_found = -1;
    int key_not_found_full = -1;
    int was_changed_i = 0;
    int was_changed = 0;
    int current_gl_index = 0;
    int max_n = 0;

    for (int i = 0; i < gld_size / 8; i++) {
        for (int k = 0; k < gl_step * 8; k++) {
            good_list_tmp[k] = -1;
        }
        for (int p = 0; p < 8; p++) {
            good_list_tmp[p * gl_step + good_list_debug[i * 8 * 7 + p * 7 + 3]] = good_list_debug[i * 7 * 8 + p * 7];
            good_list_tmp[p * gl_step + good_list_debug[i * 8 * 7 + p * 7 + 4]] = good_list_debug[i * 7 * 8 + p * 7 + 1];
            good_list_tmp[p * gl_step + good_list_debug[i * 8 * 7 + p * 7 + 5]] = good_list_debug[i * 7 * 8 + p * 7 + 2];
        }

        for (int n = 0; n < gl_step; n++) {
            was_changed = 0;
            for (int o = 0; o < 8; o++) {
                if (good_list_debug[i * 8 * 7 + o * 7 + 6] > 0) {
                    continue;
                }
                was_changed_i = 0;
                for (j = 0; j < el_size; j++) {
        //             printf("%ld %ld %ld - %ld %ld %ld: %ld\n", exp_list[i * 7], exp_list[i * 7 + 1],
        //                   exp_list[i * 7 + 2], exp_list[i * 7 + 3], exp_list[i * 7 + 4],
        //                   exp_list[i * 7 + 5], exp_list[i * 7 + 6]);
                    vals_found = 0;
                    key_not_found = -1;
                    key_not_found_full = -1;
                    for (index_key = 0; index_key < exp_list[j * 7 + 6]; index_key++) {
                        if (good_list_tmp[o * gl_step + exp_list[j * 7 + 3 + index_key]] == exp_list[j * 7 + index_key]) {
                            vals_found++;
                        }
                        else if (good_list_tmp[o * gl_step + exp_list[j * 7 + 3 + index_key]] == -1) {
                            key_not_found = index_key;
                            key_not_found_full = exp_list[j * 7 + 3 + index_key];
                        }
                    }

                    if (vals_found == (exp_list[j * 7 + 6] - 1) && key_not_found != -1) {
                        //good_list_analyze[i * gl_step + key_not_found] = j;
                        if (exp_list[j * 7 + key_not_found] == 0) {
                            good_list_tmp[o * gl_step + key_not_found_full] = 1;
                        } else {
                            good_list_tmp[o * gl_step + key_not_found_full] = 0;
                        }
                    } else if (vals_found == exp_list[j * 7 + 6]) {
                        good_list_debug[i * 8 * 7 + o * 7 + 6] = 2;
                        //good_list_analyze[i * gl_step + 50] = j;
                    } else {
                        continue;
                    }
                    was_changed = 1;
                    was_changed_i = 1;
                    break;
                }

                if (was_changed_i == 0) {
                    if (good_list_debug[i * 8 * 7 + o * 7 + 6] < 0) {
                        for (int j = 0; j < 8; j++) {
                            if (good_list_debug[(i * 8 + j) * 7 + 6] < 0) {
                                good_list_debug[(i * 8 + j) * 7 + 6] = 1;
                            }
                        }
                        break;
                    }
                }
            }
            if (was_changed == 0) {
                if (max_n < n) {
                    max_n = n;
                }
                break;
            }
        }
    }

    return max_n;
}

__declspec(dllexport) long
exclude_all_min_get(long len_fk, short *full_three,
                    long ta_size, short *exp_list, long el_size,
                    char* good_list_one)
{
    int index_key;
    int vals_found = 0;
    int key_not_found = -1;
    int key_not_found_full = -1;
    int was_changed;
    int current_gl_index = 0;
    int max_n = 0;
    char counter_t;
    char counter_1;
    char good_list_tmp[len_fk];
    unsigned char mask_0 = 1;
    unsigned char mask_1 = 1 << 1;
    unsigned char mask_2 = 1 << 2;

    //printf("len_fk %ld\n", len_fk);
    for (int i = 0; i < 1; i++) {
        counter_t = 0;
        counter_1 = 0;
        for (int z = 1; z < 129; z *= 2) {
            for (int k = 0; k < len_fk; k++) {
                good_list_one[counter_t * len_fk + k] = 2;
            }
            good_list_one[counter_t * len_fk + full_three[i * 3]] = (counter_t & mask_2) >> 2;
            good_list_one[counter_t * len_fk + full_three[i * 3 + 1]] = (counter_t & mask_1) >> 1;
            good_list_one[counter_t * len_fk + full_three[i * 3 + 2]] = (counter_t & mask_0);
            continue;
            for (int n = 0; n < len_fk; n++) {
                was_changed = 0;
                for (int j = 0; j < el_size * 7; j += 7) {
                    vals_found = 0;
                    key_not_found = -1;
                    for (index_key = 0; index_key < exp_list[j + 6]; index_key++) {
                        if (good_list_one[counter_t * len_fk + exp_list[j + 3 + index_key]] == exp_list[j + index_key]) {
                            vals_found++;
                        } else if (good_list_one[counter_t * len_fk + exp_list[j + 3 + index_key]] == 2) {
                            key_not_found = index_key;
                        } else {
                            break;
                        }
                    }

                    if (vals_found == (exp_list[j + 6] - 1) && key_not_found != -1) {
                        good_list_one[counter_t * len_fk + exp_list[j + 3 + key_not_found]] = (exp_list[j + key_not_found] == 0);
                        was_changed = 1;
                    } else if (vals_found == exp_list[j + 6]) {
                        //threes_analyze[i] |= z;
                        was_changed = 0;
                        counter_1++;
                        if (counter_1 == 8) {
                            return -1;
                        }
                        break;
                    }
                }
                if (was_changed == 0) {
                    if (n > max_n) {
                        max_n = n;
                    }
                    break;
                }
            }
            counter_t++;
        }
    }
    //printf("Max n: %ld\n", max_n);
    return 0;
}


__declspec(dllexport) long
exclude_all_min(unsigned char *threes_analyze, long len_fk, short *full_three,
                 long ta_size, short *exp_list, long el_size, char *one_vals,
                 char *good_list_one, long *double_exp, long *one_exp)
{
    int index_key;
    int vals_found;
    int key_not_found;
    int key_not_found_full;
    int was_changed;
    int max_n = 0;
    int is_good_one = 1;
    int counter_t;
    int counter_1;
    int good_list_tmp[len_fk];
    int n_0_exp[len_fk * 3 + 90];
    int n_0_exp_counter;
    unsigned char mask_0 = 1;
    unsigned char mask_1 = 1 << 1;
    unsigned char mask_2 = 1 << 2;

    //printf("len_fk %ld\n", len_fk);
    for (int i = 0; i < ta_size; i++) {
        //printf("II %ld\n", i);
        counter_t = 0;
        counter_1 = 0;

        n_0_exp_counter = 0;
        for (int j = 0; j < 30; j++) {
            if (double_exp[full_three[i * 3] * (len_fk - 1) * 30 + full_three[i * 3 + 1] * 30 + j] != -1) {
                n_0_exp[n_0_exp_counter++] = 7 * double_exp[full_three[i * 3] * (len_fk - 1) * 30 + full_three[i * 3 + 1] * 30 + j];
            } else {
                break;
            }
        }
        for (int j = 0; j < 30; j++) {
            if (double_exp[full_three[i * 3] * (len_fk - 1) * 30 + full_three[i * 3 + 2] * 30 + j] != -1) {
                n_0_exp[n_0_exp_counter++] = 7 * double_exp[full_three[i * 3] * (len_fk - 1) * 30 + full_three[i * 3 + 2] * 30 + j];
            } else {
                break;
            }
        }
        for (int j = 0; j < 30; j++) {
            if (double_exp[full_three[i * 3 + 1] * (len_fk - 1) * 30 + full_three[i * 3 + 2] * 30 + j] != -1) {
                n_0_exp[n_0_exp_counter++] = 7 * double_exp[full_three[i * 3 + 1] * (len_fk - 1) * 30 + full_three[i * 3 + 2] * 30 + j];
            } else {
                break;
            }
        }
        for (int j = 0; j < len_fk; j++) {
            if (one_exp[full_three[i * 3] * len_fk + j] != -1) {
                n_0_exp[n_0_exp_counter++] = 7 * one_exp[full_three[i * 3] * len_fk + j];
            } else {
                break;
            }
        }
        for (int j = 0; j < len_fk; j++) {
            if (one_exp[full_three[i * 3 + 1] * len_fk + j] != -1) {
                n_0_exp[n_0_exp_counter++] = 7 * one_exp[full_three[i * 3 + 1] * len_fk + j];
            } else {
                break;
            }
        }
        for (int j = 0; j < len_fk; j++) {
            if (one_exp[full_three[i * 3 + 2] * len_fk + j] != -1) {
                n_0_exp[n_0_exp_counter++] = 7 * one_exp[full_three[i * 3 + 2] * len_fk + j];
            } else {
                break;
            }
        }
        if (n_0_exp_counter == 0) {
            continue;
        }

        //printf("EXp cou %ld\n", n_0_exp_counter);
        for (int z = 1; z < 129; z *= 2) {
            if (threes_analyze[i] & z) {
                 counter_1++;
                 counter_t++;
                 continue;
            }
            for (int k = 0; k < len_fk; k++) {
                good_list_tmp[k] = 2;
            }
            good_list_tmp[full_three[i * 3]] = (counter_t & mask_2) >> 2;
            good_list_tmp[full_three[i * 3 + 1]] = (counter_t & mask_1) >> 1;
            good_list_tmp[full_three[i * 3 + 2]] = (counter_t & mask_0);
            was_changed = 0;

            for (int j = 0; j < n_0_exp_counter; j++) {
                vals_found = 0;
                key_not_found = -1;
                for (index_key = 0; index_key < exp_list[n_0_exp[j] + 6]; index_key++) {
                    if (good_list_tmp[exp_list[n_0_exp[j] + 3 + index_key]] == exp_list[n_0_exp[j] + index_key]) {
                        vals_found++;
                    } else if (good_list_tmp[exp_list[n_0_exp[j] + 3 + index_key]] == 2) {
                        key_not_found = index_key;
                    } else {
                        break;
                    }
                }

                if (vals_found == (exp_list[n_0_exp[j] + 6] - 1) && key_not_found != -1) {
                    good_list_tmp[exp_list[n_0_exp[j] + 3 + key_not_found]] = (exp_list[n_0_exp[j] + key_not_found] == 0);
                    was_changed = 1;
                } else if (vals_found == exp_list[n_0_exp[j] + 6]) {
                    threes_analyze[i] |= z;
                    was_changed = 0;
                    counter_1++;
                    if (counter_1 == 8) {
                        return -1;
                    }
                    break;
                }
            }

            if (was_changed == 0) {
                counter_t++;
                continue;
            }

            for (int n = 0; n < len_fk; n++) {
                was_changed = 0;
                for (int j = 0; j < el_size * 7; j += 7) {
                    vals_found = 0;
                    key_not_found = -1;
                    for (index_key = 0; index_key < exp_list[j + 6]; index_key++) {
                        if (good_list_tmp[exp_list[j + 3 + index_key]] == exp_list[j + index_key]) {
                            vals_found++;
                        } else if (good_list_tmp[exp_list[j + 3 + index_key]] == 2) {
                            key_not_found = index_key;
                        } else {
                            break;
                        }
                    }

                    if (vals_found == (exp_list[j + 6] - 1) && key_not_found != -1) {
                        good_list_tmp[exp_list[j + 3 + key_not_found]] = (exp_list[j + key_not_found] == 0);
                        was_changed = 1;
                    } else if (vals_found == exp_list[j + 6]) {
                        threes_analyze[i] |= z;
                        was_changed = 0;
                        counter_1++;
                        if (counter_1 == 8) {
                            return -1;
                        }
                        break;
                    }
                }
                if (was_changed == 0) {
                    if (n > max_n) {
                        max_n = n;
                    }
                    break;
                }
            }
            counter_t++;
        }
    }
    printf("Max n: %ld\n", max_n);
    return 0;
}


int check_one_o(unsigned char threes_analyze_i, int *one_list, int *val,
                int three_i, int three_in_v_1, int three_in_v_2,
                int three_in_1, int three_in_2, int three_not_in,
                int three_not_in_f_1,int ta_index) {
    int was_in = 0;
    int val_c_three_in_1 = -1;
    int val_c_three_in_2 = -1;
    int val_c_three_not_in = -1;
    int val_three_in_v_1 = val[three_in_v_1];
    int val_three_in_v_2 = val[three_in_v_2];
    int val_8[24] = { 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1};
    int one_tmp[2] = { -1, -1};

    for (int z = 1; z < 129; z *= 2) {
        if (threes_analyze_i & z) {
//            if (three_i == 699930 && ta_index == 718458) {
//                printf("Z %ld\n", z);
//            }
            three_in_1 += 3;
            three_in_2 += 3;
            three_not_in += 3;
            continue;
        }
        val_c_three_in_1 = val_8[three_in_1];
        val_c_three_in_2 = val_8[three_in_2];
        val_c_three_not_in = val_8[three_not_in];
        three_in_1 += 3;
        three_in_2 += 3;
        three_not_in += 3;
        if (val_c_three_in_1 == val_three_in_v_1 && val_c_three_in_2 == val_three_in_v_2) {
            was_in = 1;
            one_tmp[val_c_three_not_in] = 1;
        }
    }
    if (was_in == 0) {
//        if (ta_index == 718458) {
//            printf("rem3 %ld %ld %ld %ld\n", three_i, val[0], val[1], val[2]);
//        }
        return 1;
    }
    //printf("thif1 %ld\n", three_not_in_f_1);
    if (one_list[0] == 0) {
        one_list[0] = -1;
        one_list[1] = one_tmp[0];
        one_list[2] = one_tmp[1];
    } else {
        if (one_tmp[0] == -1) {
            one_list[1] = one_tmp[0];
        }
        if (one_tmp[1] == -1) {
            one_list[2] = one_tmp[1];
        }
        if (one_list[1] == -1 && one_list[2] == -1) {
//            if (ta_index == 718458) {
//                printf("rem4 %ld %ld %ld, %ld", three_i, val[0], val[1], val[2]);
//            }
            return 1;
        }
    }

    return 0;
}

unsigned char
check_one(unsigned char *threes_analyze, long *val_v, long len_fk,
    long ta_index, short *three_t, long *indexes) {
    int three_i;
    int three_in_v_1;
    int three_in_v_2;
    int three_in_1;
    int three_in_2;
    int three_not_in;
    int three_not_in_f_1;
    int index_tmp;
    int counter_z;
    int val_t[24];
    int one_list[24];
    unsigned char mask_0 = 1;
    unsigned char mask_1 = 1 << 1;
    unsigned char mask_2 = 1 << 2;
    unsigned char result = 0;
    //printf("%ld", val_v);
    for (int z = 0; z < 8; z++) {
        if (val_v[z] != -1) {
            val_t[z * 3] = (val_v[z] & mask_2) >> 2;
            val_t[z * 3 + 1] = (val_v[z] & mask_1) >> 1;
            val_t[z * 3 + 2] = (val_v[z] & mask_0);
        }
    }
    for (int indx_one = 0; indx_one < len_fk; indx_one++) {
        if (indx_one == three_t[0] || indx_one == three_t[1] || indx_one == three_t[2]) {
            continue;
        }
        three_not_in_f_1 = indx_one;
        for (int g = 0; g < 24; g++) {
            one_list[g] = 0;
        }
        for (int k = 0; k < 3; k++) {
            if (indx_one < three_t[0]) {
                //printf("1\n");
                if (k == 0) {
                    index_tmp = indexes[indx_one * (len_fk - 2) + three_t[0] - indx_one - 1];
                    three_i = index_tmp + three_t[1] - three_t[0] - 1;
                    three_in_v_1 = 0;
                    three_in_v_2 = 1;
                    three_in_1 = 1;
                    three_in_2 = 2;
                    three_not_in = 0;
                } else if (k == 1) {
                    three_i = index_tmp + three_t[2] - three_t[0] - 1;
                    three_in_v_2 = 2;
                } else {
                    three_i = indexes[indx_one * (len_fk - 2) + three_t[1] - indx_one - 1] + three_t[2] - three_t[1] - 1;
                    three_in_v_1 = 1;
                }
            } else if (three_t[0] < indx_one && indx_one < three_t[1]) {
                //printf("2\n");
                if (k == 0) {
                    index_tmp = indexes[three_t[0] * (len_fk - 2) + indx_one - three_t[0] - 1];
                    three_i = index_tmp + three_t[1] - indx_one - 1;
                    three_in_v_1 = 0;
                    three_in_v_2 = 1;
                    three_in_1 = 0;
                    three_in_2 = 2;
                    three_not_in = 1;
                } else if (k == 1) {
                    three_i = index_tmp + three_t[2] - indx_one - 1;
                    three_in_v_2 = 2;
                } else {
                    three_i = indexes[indx_one * (len_fk - 2) + three_t[1] - indx_one - 1] + three_t[2] - three_t[1] - 1;
                    three_in_v_1 = 1;
                    three_in_1 = 1;
                    three_not_in = 0;
                }
            } else if (three_t[1] < indx_one && indx_one < three_t[2]) {
                //printf("3\n");
                if (k == 0) {
                    three_i = indexes[three_t[0] * (len_fk - 2) + three_t[1] - three_t[0] - 1] + indx_one - three_t[1] - 1;
                    three_in_v_1 = 0;
                    three_in_v_2 = 1;
                    three_in_1 = 0;
                    three_in_2 = 1;
                    three_not_in = 2;
                } else if (k == 1) {
                    three_i = indexes[three_t[0] * (len_fk - 2) + indx_one - three_t[0] - 1] + three_t[2] - indx_one - 1;
                    three_in_v_2 = 2;
                    three_in_2 = 2;
                    three_not_in = 1;
                } else {
                    three_i = indexes[three_t[1] * (len_fk - 2) + indx_one - three_t[1] - 1] + three_t[2] - indx_one - 1;
                    three_in_v_1 = 1;
                }
            } else {
                //printf("4\n");
                if (k == 0) {
                    three_i = indexes[three_t[0] * (len_fk - 2) + three_t[1] - three_t[0] - 1] + indx_one - three_t[1] - 1;
                    three_in_v_1 = 0;
                    three_in_v_2 = 1;
                    three_in_1 = 0;
                    three_in_2 = 1;
                    three_not_in = 2;
                } else if (k == 1) {
                    three_i = indexes[three_t[0] * (len_fk - 2) + three_t[2] - three_t[0] - 1] + indx_one - three_t[2] - 1;
                    three_in_v_2 = 2;
                } else {
                    three_i = indexes[three_t[1] * (len_fk - 2) + three_t[2] - three_t[1] - 1] + indx_one - three_t[2] - 1;
                    three_in_v_1 = 1;
                }
            }
            //printf("three_i %ld %ld", three_i, three_not_in_f_1);
//            if (threes_analyze[three_i] == 0) {
//                continue;
//            }
            counter_z = 0;
            for (int z = 1; z < 129; z *= 2) {
                if (threes_analyze[three_i] & z) {
                    counter_z += 1;
                    break;
                }
            }
            if (counter_z == 0) {
                continue;
            }
            for (int w = 0; w < 8; w++) {
                if (val_v[w] != -1 && !(result & (1 << w))) {
                    result |= check_one_o(threes_analyze[three_i], &one_list[w * 3],
                        &val_t[w * 3], three_i, three_in_v_1, three_in_v_2,
                        three_in_1, three_in_2, three_not_in, three_not_in_f_1, ta_index) << w;
                }
            }
        }
    }

    return result;
}


__declspec(dllexport) long
clean_three(unsigned char *threes_analyze, long ta_index, long len_fk,
            long *indexes, short *three_t)
{
    int counter_clean = 0;
    int i = -1;
    long val_v[8] = { -1, -1, -1, -1, -1, -1, -1, -1};
    unsigned char result;

    for (int z = 1; z < 129; z *= 2) {
        i++;
        if (!(threes_analyze[ta_index] & z)) {
            val_v[i] = i;
        }
    }
    result = check_one(threes_analyze, val_v, len_fk, ta_index, three_t, indexes);
    i = -1;
    for (int z = 1; z < 129; z *= 2) {
        i++;
        if (result & z && val_v[i] != -1) {
            counter_clean += 1;
            threes_analyze[ta_index] |= z;
        }
    }

    for (int z = 1; z < 129; z *= 2) {
        if (!(threes_analyze[ta_index] & z)) {
            //printf("Clean ta index %ld\n", ta_index);
            return counter_clean;
        }
    }
    //printf("Ta ibdex rem %ld %ld %ld %ld\n", ta_index, three_t[0], three_t[1], three_t[2]);

    return -1;
}


__declspec(dllexport) long
clean_threes(unsigned char *threes_analyze, long start, long len_fk,
             long *indexes, short *full_three, long len_ft,
             long *double_list, long *tmp_keys, long *three_in_d)
{
    int counter_clean = 0;
    int counter_clean_t = 0;

    for (int i = 0; i < len_ft; i++) {
        //printf("I %ld\n", i);
//        if (start + i == 699930) {
//            printf("III %ld %ld %ld %ld\n", start + i, full_three[i * 3], full_three[i * 3 + 1], full_three[i * 3 + 2]);
//        }
        counter_clean_t = clean_three(
            threes_analyze, start + i, len_fk, indexes, &full_three[i * 3]
        );
        if (counter_clean_t == -1) {
            //printf("Clean threes %ld %ld %ld %ld\n", start + i, full_three[i * 3], full_three[i * 3 + 1], full_three[i * 3 + 2]);
            return -1;
        }
        //printf("Counter clean %ld\n", counter_clean);
        counter_clean += counter_clean_t;
    }

    return counter_clean;
}

__declspec(dllexport) long
get_full_three(short *full_three, long len_fk)
{
    int ft_index = 0;
    int is_in = 0;

    for (int i = 0; i < len_fk - 2; i++) {
        for (int j = i + 1; j < len_fk - 1; j++) {
            for (int k = j + 1; k < len_fk; k++) {
                full_three[ft_index * 3] = i;
                full_three[ft_index * 3 + 1] = j;
                full_three[ft_index * 3 + 2] = k;
                //printf("%ld %ld %ld\n", full_three[ft_index * 3], full_three[ft_index * 3 + 1],
                //    full_three[ft_index * 3 + 2]);
                ft_index++;
            }
        }
    }

    return ft_index;
}


__declspec(dllexport) int
get_threes_analyze(unsigned char *threes_analyze, short *full_three, long len_ft) {
    int clean_len = 0;
    int counter = 0;

    for (int i = 0; i < len_ft; i++) {
        counter = 0;
        for (int z = 1; z < 129; z *= 2) {
            if (threes_analyze[i] & z) {
                clean_len++;
                counter++;
            }
        }
        if (counter == 8) {
            //printf("No solution %ld %ld %ld\n", full_three[i * 3],
            //    full_three[i * 3 + 1], full_three[i * 3 + 2]);
            return 0;
        }
    }
    //printf("Len after first step %ld\n", len_ft * 8 - clean_len);

    return len_ft * 8 - clean_len;
}


__declspec(dllexport) long
get_clauses_new(short *expression_list, short *expression_list_new,
                long *tmp_final_good, long *full_key, long len_el, long len_fk)
{
    short not_good_key[3];
    short not_good_val[3];
    short candidate[7];
    int cur_not;
    int was_good = 0;
    int cur_indx = 0;
    int was_in = 0;
    int was_in_indx = 0;

    for (int i = 0; i < len_el; i++) {
        cur_not = 0;
        was_good = 1;
        for (int j = 0; j < expression_list[i * 7 + 6]; j++) {
            if (tmp_final_good[expression_list[i * 7 + 3 + j]] == -1) {
                not_good_key[cur_not] = expression_list[i * 7 + 3 + j];
                not_good_val[cur_not] = expression_list[i * 7 + j];
                cur_not++;
            } else if (expression_list[i * 7 + j] != tmp_final_good[expression_list[i * 7 + 3 + j]]) {
                was_good = 0;
                break;
            }
        }
        if (was_good == 0) {
            continue;
        }
        was_in = 0;
        for (int k = 0; k < cur_not; k++) {
            for (int d = 0; d < len_fk; d++) {
                if (full_key[d] == not_good_key[k]) {
                    candidate[3 + k] = d;
                    break;
                }
            }
            candidate[k] = not_good_val[k];
        }
        if (cur_not == 0) {
            continue;
        }
        candidate[6] = cur_not;
        for (int k = 0; k < cur_indx; k++) {
            was_in_indx = 0;
            if (expression_list_new[k * 7 + 6] != cur_not) {
                continue;
            }
            for (int z = 0; z < cur_not; z++) {
                if (expression_list_new[k * 7 + 3 + z] == candidate[3 + z] &&
                    expression_list_new[k * 7 + z] == candidate[z]) {
                    was_in_indx++;
                }
            }
            if (was_in_indx == cur_not) {
                was_in = 1;
                break;
            }
        }
        if (was_in == 1) {
            continue;
        }
//         if (cur_not == 1) {
//             printf("%ld %ld - %ld %ld\n", not_good_key[0], not_good_val[0], candidate[0], candidate[4]);
//         }
        for (int j = 0; j < cur_not; j++) {
            expression_list_new[cur_indx * 7 + 3 + j] = candidate[j + 3];
            expression_list_new[cur_indx * 7 + j] = candidate[j];
        }
        expression_list_new[cur_indx * 7 + 6] = candidate[6];
        cur_indx++;
    }

    return cur_indx;
}

__declspec(dllexport) int
get_new_expressions(unsigned char *threes_analyze, short *new_expressions, short *full_three,
                    long ta_len, long len_ft, long len_el)
{
    int counter;
    int vals_8_one[8];
    int index;
    int exp_counter = 0;
    int vals_4_0[4];
    int vals_4_1[4];
    int vals_4_2[4];
    int is_in;
    int val_8[24] = { 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1};
    int val_4[16] = { 0, 0, 0, 1, 1, 0, 1, 1};

    for (int i = 0; i < ta_len; i++) {
        for (int z = 0; z < 8; z++) {
            vals_8_one[z] = 0;
        }
        index = 0;
        counter = 0;
        for (int z = 1; z < 129; z *= 2) {
            if (threes_analyze[i] & z) {
                counter++;
            } else {
                vals_8_one[index] = 1;
            }
            index++;
        }
        if (counter >= 2) {
            for (int z = 0; z < 4; z++) {
                vals_4_0[z] = 0;
                vals_4_1[z] = 0;
                vals_4_2[z] = 0;
            }
            for (int z = 0; z < 8; z++) {
                if (vals_8_one[z] == 1) {
                    vals_4_0[val_8[z * 3] * 2 + val_8[z * 3 + 1]] = 1;
                    vals_4_1[val_8[z * 3] * 2 + val_8[z * 3 + 2]] = 1;
                    vals_4_2[val_8[z * 3 + 1] * 2 + val_8[z * 3 + 2]] = 1;
                }
            }
            for (int z = 0; z < 4; z++) {
                if (vals_4_0[z] == 0) {
                    is_in = 0;
                    for (int d = 0; d < exp_counter; d+=7) {
                        if (new_expressions[d] == val_4[z * 2] &&
                            new_expressions[d + 1] == val_4[z * 2 + 1] &&
                            new_expressions[d + 3] == full_three[i * 3] &&
                            new_expressions[d + 4] == full_three[i * 3 + 1]) {
                            is_in = 1;
                        }
                    }
                    if (is_in == 0) {
                        new_expressions[exp_counter] = val_4[z * 2];
                        new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                        new_expressions[exp_counter + 3] = full_three[i * 3];
                        new_expressions[exp_counter + 4] = full_three[i * 3 + 1];
                        new_expressions[exp_counter + 6] = 2;
                        exp_counter += 7;
                    }
                }
                if (vals_4_1[z] == 0) {
                    is_in = 0;
                    for (int d = 0; d < exp_counter; d+=7) {
                        if (new_expressions[d] == val_4[z * 2] &&
                            new_expressions[d + 1] == val_4[z * 2 + 1] &&
                            new_expressions[d + 3] == full_three[i * 3] &&
                            new_expressions[d + 4] == full_three[i * 3 + 2]) {
                            is_in = 1;
                        }
                    }
                    if (is_in == 0) {
                        new_expressions[exp_counter] = val_4[z * 2];
                        new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                        new_expressions[exp_counter + 3] = full_three[i * 3];
                        new_expressions[exp_counter + 4] = full_three[i * 3 + 2];
                        new_expressions[exp_counter + 6] = 2;
                        exp_counter += 7;
                    }
                }
                if (vals_4_2[z] == 0) {
                    is_in = 0;
                    for (int d = 0; d < exp_counter; d+=7) {
                        if (new_expressions[d] == val_4[z * 2] &&
                            new_expressions[d + 1] == val_4[z * 2 + 1] &&
                            new_expressions[d + 3] == full_three[i * 3 + 1] &&
                            new_expressions[d + 4] == full_three[i * 3 + 2]) {
                            is_in = 1;
                        }
                    }
                    if (is_in == 0) {
                        new_expressions[exp_counter] = val_4[z * 2];
                        new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                        new_expressions[exp_counter + 3] = full_three[i * 3 + 1];
                        new_expressions[exp_counter + 4] = full_three[i * 3 + 2];
                        new_expressions[exp_counter + 6] = 2;
                        exp_counter += 7;
                    }
                }
            }
            if (exp_counter >= 7 * 9950) {
                break;
            }
            //printf("C_E %ld\n", exp_counter);
        }
        if (exp_counter >= 7 * 9950) {
            break;
        }
    }
    //printf("C_E %ld\n", exp_counter / 7);

    return exp_counter / 7;
}