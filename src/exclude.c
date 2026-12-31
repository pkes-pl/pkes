#include <stdio.h>


__declspec(dllexport) void
check_three(int *full_three, short *exp_list, short *two_list, short *three_list,
            int len_ft, int el_size, int two_size) {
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


__declspec(dllexport) int
check_number(short *exp_list, short *pre_list, short *post_list,
             short *possible_list, short *candidate, short *counter_possible,
             short *expected_counter_double, short *best_counter_double,
             int el_size, int list_size, int len_fk,
             int pre_arg_size, int post_arg_size, int possible_counter) {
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
    int best_candidate_index = 0;
    int better_counter = 0;
    int better_counter_300 = 0;
    int best_counter_max = 0;
    int best_counter_one_max = 0;
    int was_300 = 0;
    int was_double_max;
    int double_max;
    int one_max;

    for (int o = 0; o < 21; o++) {
        best_counter_double[o] = 0;
    }

    for (int i = 0; i < list_size; i++) {
        printf("I %ld\n", i);
        if (pre_list[i * pre_arg_size] == -1) {
            break;
        }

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
//                         if (post_arg_size == 5 && candidate[4] == 244) {
//                             printf("%ld %ld %ld %ld %ld\n", candidate[0], candidate[1], candidate[2],
//                                 candidate[3], candidate[4]);
//                         }
//                         if (post_arg_size == 5 && candidate[4] == 244)  {
//                             printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
//                             exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
//                             exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
//                             printf("%ld, %ld\n", one_key_rem, one_val_rem);
//                         }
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
//                                         if (post_arg_size == 5 && candidate[4] == 244)  {
//                                             printf("%ld %ld %ld - %ld %ld %ld %ld\n", exp_list[p * 7], exp_list[p * 7 + 1],
//                                             exp_list[p * 7 +  2], exp_list[p * 7 + 3], exp_list[p * 7 + 4],
//                                             exp_list[p * 7 + 5], exp_list[p * 7 + 6]);
//                                             printf("%ld, %ld\n", one_key_rem, one_val_rem);
//                                             printf("%ld %ld %ld %ld %ld - %ld %ld %ld %ld %ld\n", candidate[0], candidate[1], candidate[2],
//                                                 candidate[3], candidate[4], possible_list_tmp[0],
//                                                 possible_list_tmp[1], possible_list_tmp[2],
//                                                 possible_list_tmp[3], possible_list_tmp[4]);
//                                         }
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
                    was_300 = 1;
                }
                if (best_counter_double[20] > 0 && best_counter_double[20] == counter_double[20]) {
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
                double_max = 0;
                one_max = 0;
                for (int o = 0; o < 20; o++) {
                    if (counter_double[o] == 2) {
                        double_max = o + 1;
                    }
                    if (counter_double[o] == 1) {
                        one_max = o + 1;
                    }
//                     if (counter_double[o] == 2 && best_counter_double[o] < counter_double[o]) {
//                         better_counter++;
//                         if (o == 0) {
//                             better_counter++;
//                         }
//                         break;
//                     }
//                     if (counter_double[o] == 2 && best_counter_max == o) {
//                         was_double_max = 1;
//                         better_counter++;
//                     }
//                     if (counter_double[o] == 1 && o > best_counter_one_max && was_double_max) {
//                         better_counter++;
//                     }
                }
//                 printf("MX %ld %ld %ld %ld\n", double_max, one_max, best_counter_max, best_counter_one_max);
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
                if (better_counter_300 == 1 && best_counter_max < 2 ||
                    was_300 && (double_max > best_counter_max && double_max > 1 ||
                    double_max == best_counter_max && one_max > best_counter_one_max &&
                    double_max > 1) || was_300 == 0 &&
                    (best_counter_max > 1 || double_max > 1) &&
                    (double_max > best_counter_max ||
                    double_max == best_counter_max && one_max > best_counter_one_max)
                    || was_300 == 0 && best_counter_max <= 1 &&
                    one_max > best_counter_one_max) {
                //if (better_counter > 1 || better_counter_300 == 1) {
                    best_candidate_index = pl_counter;
                    for (int o = 0; o < 21; o++) {
                        best_counter_double[o] = counter_double[o];
                        if (best_counter_double[o] == 2) {
                            best_counter_max = o + 1;
                        }
                        if (best_counter_double[o] == 1) {
                            best_counter_one_max = o + 1;
                        }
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
    printf("BCI %ld - Counter %ld\n", best_candidate_index, pl_counter);

    return best_candidate_index;
}



__declspec(dllexport) int
check_number_one(short *exp_list, short *pre_list, short *post_list,
                 short *possible_list, short *candidate, short *counter_possible,
                 short *expected_counter_double, short *best_counter_double,
                 int el_size, int list_size, int len_fk,
                 int pre_arg_size, int post_arg_size, int possible_counter) {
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
                //if (better_counter_300 == 1 || better_counter > 1) {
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


__declspec(dllexport) int
exclude_all_min(unsigned char *threes_analyze, int len_fk, short *full_three,
                int ta_size, short *exp_list, int el_size, int *exp_0,
                int *exp_1, int *indexes, int start, int is_two)
{
    int vals_found;
    int key_not_found;
    int was_changed;
    int max_n = 0;
    int counter_t;
    int counter_1;
    int counter_1_full = 8;
    int counter_all = 0;
    int cur_val;
    int range = 129;
    int indexes_counter;
    int new_vals[len_fk];
    char good_list_tmp[len_fk];
    unsigned char mask_0 = 1;
    unsigned char mask_1 = 1 << 1;
    unsigned char mask_2 = 1 << 2;

    if (is_two == 1) {
        range = 9;
        counter_1_full = 4;
    }

    //printf("len_fk %ld\n", len_fk);
    for (int i = 0; i < ta_size; i++) {
        //printf("II %ld\n", i);
        counter_t = 0;
        counter_1 = 0;
        for (int z = 1; z < range; z *= 2) {
            if (threes_analyze[start + i] & z) {
                 counter_1++;
                 counter_t++;
                 counter_all++;
                 continue;
            }
            cur_val = 0;
            for (int k = 0; k < len_fk; k++) {
                good_list_tmp[k] = 2;
            }
            if (is_two == 0) {
                good_list_tmp[full_three[i * 3]] = (counter_t & mask_2) >> 2;
                good_list_tmp[full_three[i * 3 + 1]] = (counter_t & mask_1) >> 1;
                good_list_tmp[full_three[i * 3 + 2]] = (counter_t & mask_0);
                new_vals[cur_val++] = full_three[i * 3];
                new_vals[cur_val++] = full_three[i * 3 + 1];
                new_vals[cur_val++] = full_three[i * 3 + 2];
            } else {
                good_list_tmp[full_three[i * 2]] = (counter_t & mask_1) >> 1;
                good_list_tmp[full_three[i * 2 + 1]] = (counter_t & mask_0);
                new_vals[cur_val++] = full_three[i * 2];
                new_vals[cur_val++] = full_three[i * 2 + 1];
            }

            was_changed = 0;
            for (int t = 0; t < cur_val; t++) {
                indexes_counter = 0;
                if (good_list_tmp[new_vals[t]] == 0) {
                    for (int f = 0; f < len_fk * 10; f++) {
                        if (exp_0[new_vals[t] * len_fk * 10 + f] == -1) {
                            break;
                        }
                        indexes[indexes_counter++] = 7 * exp_0[new_vals[t] * len_fk * 10 + f];
                    }
                } else {
                    for (int f = 0; f < len_fk * 10; f++) {
                        if (exp_1[new_vals[t] * len_fk * 10 + f] == -1) {
                            break;
                        }
                        indexes[indexes_counter++] = 7 * exp_1[new_vals[t] * len_fk * 10 + f];
                    }

                }
                for (int j = 0; j < indexes_counter; j++) {
                    vals_found = 0;
                    key_not_found = -1;
                    for (int index_key = 0; index_key < exp_list[indexes[j] + 6]; index_key++) {
                        if (good_list_tmp[exp_list[indexes[j] + 3 + index_key]] == exp_list[indexes[j] + index_key]) {
                            vals_found++;
                        } else if (good_list_tmp[exp_list[indexes[j] + 3 + index_key]] & mask_1) {
                            key_not_found = index_key;
                        } else {
                            break;
                        }
                    }

                    if (vals_found == (exp_list[indexes[j] + 6] - 1) && key_not_found != -1) {
                        good_list_tmp[exp_list[indexes[j] + 3 + key_not_found]] = (exp_list[indexes[j] + key_not_found] == 0);
                        new_vals[cur_val++] = exp_list[indexes[j] + 3 + key_not_found];
                    } else if (vals_found == exp_list[indexes[j] + 6]) {
                        threes_analyze[start + i] |= z;
                        was_changed = 2;
                        counter_1++;
                        counter_all++;
                        if (counter_1 == counter_1_full) {
                            return -1;
                        }
                        break;
                    }
                }
                if (was_changed == 2) {
                    break;
                }
            }
            if (cur_val > max_n) {
                max_n = cur_val;
            }
            counter_t++;
        }
    }
    printf("Max n: %ld\n", max_n);
    return counter_all;
}


__declspec(dllexport) int
exclude_all_min_mem(unsigned char *threes_analyze, int len_fk, short *full_three,
                    char *good_list, int ta_size, short *exp_list, int el_size,
                    int *exp_0, int *exp_1, int len_ni, int is_three, int *new_exp_0,
                    int *new_exp_1, int *new_exp, int *indexes, int start, int is_two)
{
    int vals_found;
    int key_not_found;
    int was_changed;
    int max_n = 0;
    int counter_t;
    int counter_1;
    int counter_1_full = 8;
    int counter_all = 0;
    int cur_val;
    int cur_val_pre;
    int indexes_counter;
    int new_exp_counter;
    int new_vals[len_fk];
    int range = 129;
    char *good_list_tmp;
    unsigned char mask_0 = 1;
    unsigned char mask_1 = 1 << 1;
    unsigned char mask_2 = 1 << 2;

    if (is_two == 1) {
        range = 9;
        counter_1_full = 4;
    }

    //printf("len_fk %ld\n", len_fk);
    for (int i = 0; i < ta_size; i++) {
        //printf("II %ld\n", i);
        counter_t = 0;
        counter_1 = 0;
        for (int z = 1; z < range; z *= 2) {
            if (threes_analyze[start + i] & z) {
                 counter_1++;
                 counter_t++;
                 counter_all++;
                 continue;
            }
            good_list_tmp = &good_list[i * counter_1_full * len_fk + counter_t * len_fk];
            if (is_three == 1) {
                for (int k = 0; k < len_fk; k++) {
                    good_list_tmp[k] = 2;
                }
                if (is_two == 0) {
                    good_list_tmp[full_three[i * 3]] = (counter_t & mask_2) >> 2;
                    good_list_tmp[full_three[i * 3 + 1]] = (counter_t & mask_1) >> 1;
                    good_list_tmp[full_three[i * 3 + 2]] = (counter_t & mask_0);
                } else {
                    good_list_tmp[full_three[i * 2]] = (counter_t & mask_1) >> 1;
                    good_list_tmp[full_three[i * 2 + 1]] = (counter_t & mask_0);
                }
            }
            cur_val = 0;
            for (int t = 0; t < len_fk; t++) {
                if (good_list_tmp[t] != 2) {
                    new_vals[cur_val++] = t;
                }
            }

            cur_val_pre = 0;
            if (len_ni > 0) {
                cur_val_pre = cur_val;
                was_changed = 0;
                for (int t = 0; t < cur_val; t++) {
                    new_exp_counter = 0;
                    if (good_list_tmp[new_vals[t]] == 0) {
                        for (int j = 0; j < len_fk * 4; j++) {
                            if (new_exp_0[new_vals[t] * len_fk * 4 + j] == -1) {
                                break;
                            }
                            new_exp[new_exp_counter++] = 7 * new_exp_0[new_vals[t] * len_fk * 4 + j];
                        }
                    } else {
                        for (int j = 0; j < len_fk * 4; j++) {
                            if (new_exp_1[new_vals[t] * len_fk * 4 + j] == -1) {
                                break;
                            }
                            new_exp[new_exp_counter++] = 7 * new_exp_1[new_vals[t] * len_fk * 4 + j];
                        }
                    }
                    for (int j = 0; j < new_exp_counter; j++) {
                        vals_found = 0;
                        key_not_found = -1;
                        for (int index_key = 0; index_key < exp_list[new_exp[j] + 6]; index_key++) {
                            if (good_list_tmp[exp_list[new_exp[j] + 3 + index_key]] == exp_list[new_exp[j] + index_key]) {
                                vals_found++;
                            } else if (good_list_tmp[exp_list[new_exp[j] + 3 + index_key]] & mask_1) {
                                key_not_found = index_key;
                            } else {
                                break;
                            }
                        }

                        if (vals_found == (exp_list[new_exp[j] + 6] - 1) && key_not_found != -1) {
                            good_list_tmp[exp_list[new_exp[j] + 3 + key_not_found]] = (exp_list[new_exp[j] + key_not_found] == 0);
                            was_changed = 1;
                            new_vals[cur_val++] = exp_list[new_exp[j] + 3 + key_not_found];
                        } else if (vals_found == exp_list[new_exp[j] + 6]) {
                            threes_analyze[start + i] |= z;
                            was_changed = 2;
                            counter_all++;
                            counter_1++;
                            if (counter_1 == counter_1_full) {
                                return -1;
                            }
                            break;
                        }
                    }
                    if (was_changed == 2) {
                        was_changed = 0;
                        break;
                    }
                }
                if (was_changed == 0) {
                    counter_t++;
                    continue;
                }
            }

            was_changed = 0;
            for (int t = cur_val_pre; t < cur_val; t++) {
                indexes_counter = 0;
                if (good_list_tmp[new_vals[t]] == 0) {
                    for (int f = 0; f < len_fk * 10; f++) {
                        if (exp_0[new_vals[t] * len_fk * 10 + f] == -1) {
                            break;
                        }
                        indexes[indexes_counter++] = 7 * exp_0[new_vals[t] * len_fk * 10 + f];
                    }
                } else {
                    for (int f = 0; f < len_fk * 10; f++) {
                        if (exp_1[new_vals[t] * len_fk * 10 + f] == -1) {
                            break;
                        }
                        indexes[indexes_counter++] = 7 * exp_1[new_vals[t] * len_fk * 10 + f];
                    }

                }
                for (int j = 0; j < indexes_counter; j++) {
                    vals_found = 0;
                    key_not_found = -1;
                    for (int index_key = 0; index_key < exp_list[indexes[j] + 6]; index_key++) {
                        if (good_list_tmp[exp_list[indexes[j] + 3 + index_key]] == exp_list[indexes[j] + index_key]) {
                            vals_found++;
                        } else if (good_list_tmp[exp_list[indexes[j] + 3 + index_key]] & mask_1) {
                            key_not_found = index_key;
                        } else {
                            break;
                        }
                    }

                    if (vals_found == (exp_list[indexes[j] + 6] - 1) && key_not_found != -1) {
                        good_list_tmp[exp_list[indexes[j] + 3 + key_not_found]] = (exp_list[indexes[j] + key_not_found] == 0);
                        new_vals[cur_val++] = exp_list[indexes[j] + 3 + key_not_found];
                    } else if (vals_found == exp_list[indexes[j] + 6]) {
                        threes_analyze[start + i] |= z;
                        was_changed = 2;
                        counter_1++;
                        counter_all++;
                        if (counter_1 == counter_1_full) {
                            return -1;
                        }
                        break;
                    }
                }
                if (was_changed == 2) {
                    break;
                }
            }
            if (cur_val > max_n) {
                max_n = cur_val;
            }
            counter_t++;
        }
    }
    printf("Max n: %ld\n", max_n);
    return counter_all;
}


int check_one_o_for_two(unsigned char threes_analyze_i, int *one_list, int *val,
                        int three_i, int three_in_v_1, int three_in_1,
                        int three_not_in, int ta_index) {
    int was_in = 0;
    int val_c_three_in_1 = -1;
    int val_c_three_not_in = -1;
    int val_three_in_v_1 = val[three_in_v_1];
    int val_4[8] = { 0, 0, 0, 1, 1, 0, 1, 1};
    int one_tmp[2] = { -1, -1};

    for (int z = 1; z < 9; z *= 2) {
        if (threes_analyze_i & z) {
            three_in_1 += 2;
            three_not_in += 2;
            continue;
        }
        val_c_three_in_1 = val_4[three_in_1];
        val_c_three_not_in = val_4[three_not_in];
        three_in_1 += 2;
        three_not_in += 2;
        if (val_c_three_in_1 == val_three_in_v_1) {
            was_in = 1;
            one_tmp[val_c_three_not_in] = 1;
        }
    }
    if (was_in == 0) {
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
            return 1;
        }
    }

    return 0;
}


unsigned char
check_one_for_two(unsigned char *threes_analyze, int *val_v, int len_fk,
                  int ta_index, short *three_t, int *indexes)
{
    int three_i;
    int three_in_v_1;
    int three_in_1;
    int three_not_in;
    int counter_z;
    int val_t[8];
    int one_list[12];
    unsigned char mask_0 = 1;
    unsigned char mask_1 = 1 << 1;
    unsigned char zero = 0;
    unsigned char result = 0;
    //printf("%ld", val_v);
    for (int z = 0; z < 4; z++) {
        if (val_v[z] != -1) {
            val_t[z * 2] = (val_v[z] & mask_1) >> 1;
            val_t[z * 2 + 1] = (val_v[z] & mask_0);
        }
    }
    for (int indx_one = 0; indx_one < len_fk; indx_one++) {
        if (indx_one == three_t[0] || indx_one == three_t[1]) {
            continue;
        }
        for (int g = 0; g < 12; g++) {
            one_list[g] = 0;
        }
        for (int k = 0; k < 2; k++) {
            if (indx_one < three_t[0]) {
                //printf("1\n");
                if (k == 0) {
                    three_i = indexes[indx_one] + three_t[0] - indx_one - 1;
                    three_in_v_1 = 0;
                    three_in_1 = 1;
                    three_not_in = 0;
                } else {
                    three_i = indexes[indx_one] + three_t[1] - indx_one - 1;
                    three_in_v_1 = 1;
                    three_in_1 = 1;
                    three_not_in = 0;
                }
            } else if (three_t[0] < indx_one && indx_one < three_t[1]) {
                //printf("2\n");
                if (k == 0) {
                    three_i = indexes[three_t[0]] + indx_one - three_t[0] - 1;
                    three_in_v_1 = 0;
                    three_in_1 = 0;
                    three_not_in = 1;
                } else {
                    three_i = indexes[indx_one] + three_t[1] - indx_one - 1;
                    three_in_v_1 = 1;
                    three_in_1 = 1;
                    three_not_in = 0;
                }
            } else {
                //printf("3\n");
                if (k == 0) {
                    three_i = indexes[three_t[0]] + indx_one - three_t[0] - 1;
                    three_in_v_1 = 0;
                    three_in_1 = 0;
                    three_not_in = 1;
                } else {
                    three_i = indexes[three_t[1]] + indx_one - three_t[1] - 1;
                    three_in_v_1 = 1;
                    three_in_1 = 0;
                    three_not_in = 1;
                }
            }
            if (threes_analyze[three_i] == zero) {
                continue;
            }

            for (int w = 0; w < 4; w++) {
                if (val_v[w] != -1 && !(result & (1 << w))) {
                    result |= check_one_o_for_two(threes_analyze[three_i],
                        &one_list[w * 3], &val_t[w * 2], three_i, three_in_v_1,
                        three_in_1, three_not_in, ta_index) << w;
                }
            }
        }
    }

    return result;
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
            return 1;
        }
    }

    return 0;
}


unsigned char
check_one(unsigned char *threes_analyze, int *val_v, int len_fk,
          int ta_index, short *three_t, int *indexes)
{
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
    unsigned char zero = 0;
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
            if (threes_analyze[three_i] == zero) {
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


__declspec(dllexport) int
clean_three(unsigned char *threes_analyze, int ta_index,
            int len_fk, int *indexes, short *three_t, int is_two)
{
    int counter_clean = 0;
    int i = -1;
    int val_v[8] = { -1, -1, -1, -1, -1, -1, -1, -1};
    unsigned char result;
    int ta_range = 129;
    if (is_two == 1) {
        ta_range = 9;
    }

    for (int z = 1; z < ta_range; z *= 2) {
        i++;
        if (!(threes_analyze[ta_index] & z)) {
            val_v[i] = i;
        }
    }
    if (is_two == 0) {
        result = check_one(threes_analyze, val_v, len_fk, ta_index, three_t, indexes);
    } else {
        result = check_one_for_two(threes_analyze, val_v, len_fk, ta_index, three_t, indexes);
    }
    i = -1;
    for (int z = 1; z < ta_range; z *= 2) {
        i++;
        if (result & z && val_v[i] != -1) {
            counter_clean += 1;
            threes_analyze[ta_index] |= z;
        }
    }

    for (int z = 1; z < ta_range; z *= 2) {
        if (!(threes_analyze[ta_index] & z)) {
            //printf("Clean ta index %ld\n", ta_index);
            return counter_clean;
        }
    }
    //printf("Ta ibdex rem %ld %ld %ld %ld\n", ta_index, three_t[0],
    //       three_t[1], three_t[2]);

    return -1;
}


__declspec(dllexport) int
clean_threes(unsigned char *threes_analyze, int start, int len_fk,
             int *indexes, short *full_three, int len_ft, int *double_list,
             int *tmp_keys, int *three_in_d, int is_two)
{
    int counter_clean = 0;
    int counter_clean_t = 0;
    int ft_range = 3;
    if (is_two == 1) {
        ft_range = 2;
    }

    for (int i = 0; i < len_ft; i++) {
        //printf("I %ld\n", i);
        counter_clean_t = clean_three(
            threes_analyze, start + i, len_fk, indexes,
            &full_three[i * ft_range], is_two
        );
        if (counter_clean_t == -1) {
            //printf("Clean threes %ld %ld %ld %ld\n", start + i,
            //       full_three[i * 3], full_three[i * 3 + 1], full_three[i * 3 + 2]);
            return -1;
        }
        //printf("Counter clean %ld\n", counter_clean);
        counter_clean += counter_clean_t;
    }

    return counter_clean;
}


__declspec(dllexport) int
get_full_three(short *full_three, int len_fk)
{
    int ft_index = 0;
    int is_in = 0;

    for (int i = 0; i < len_fk - 2; i++) {
        for (int j = i + 1; j < len_fk - 1; j++) {
            for (int k = j + 1; k < len_fk; k++) {
                full_three[ft_index * 3] = i;
                full_three[ft_index * 3 + 1] = j;
                full_three[ft_index * 3 + 2] = k;
                ft_index++;
            }
        }
    }

    return ft_index;
}


__declspec(dllexport) int
get_full_two(short *full_two, int len_fk)
{
    int ft_index = 0;
    int is_in = 0;

    for (int i = 0; i < len_fk - 1; i++) {
        for (int j = i + 1; j < len_fk; j++) {
            full_two[ft_index * 2] = i;
            full_two[ft_index * 2 + 1] = j;
            ft_index++;
        }
    }

    return ft_index;
}


__declspec(dllexport) int
get_clauses_new(short *expression_list, short *expression_list_new,
                int *tmp_final_good, int *full_key, int len_el, int len_fk)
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
//         if (candidate[6] == 1) {
//             printf("%ld\n", cur_not);
//             printf("%ld %ld %ld - %ld %ld %ld - %ld\n", candidate[0], candidate[1], candidate[2],
//                 candidate[3], candidate[4], candidate[5], candidate[6]);
//             printf("%ld %ld %ld - %ld %ld %ld - %ld\n", expression_list[i * 7], expression_list[i * 7 + 1],
//                 expression_list[i * 7 + 2], expression_list[i * 7 + 3], expression_list[i * 7 + 4],
//                 expression_list[i * 7 + 5], expression_list[i * 7 + 6]);
//         }
        cur_indx++;
    }

    return cur_indx;
}

__declspec(dllexport) int
get_new_expressions_two(unsigned char *threes_analyze, short *new_expressions,
                        short *full_three, char* exp_mask, int ta_len,
                        int len_ft, int len_el, int len_fk, int no_double, int start)
{
    int counter;
    int vals_4_one[4];
    int index;
    int exp_counter = 0;
    int val_4[8] = { 0, 0, 0, 1, 1, 0, 1, 1};

    for (int i = 0; i < ta_len; i++) {
        for (int z = 0; z < 4; z++) {
            vals_4_one[z] = 0;
        }
        index = 0;
        counter = 0;
        for (int z = 1; z < 9; z *= 2) {
            if (threes_analyze[start + i] & z) {
                counter++;
            } else {
                vals_4_one[index] = 1;
            }
            index++;
        }
        if (counter > 0) {
            for (int z = 0; z < 4; z++) {
                if (vals_4_one[z] == 0) {
                    new_expressions[exp_counter] = val_4[z * 2];
                    new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                    new_expressions[exp_counter + 3] = full_three[i * 2];
                    new_expressions[exp_counter + 4] = full_three[i * 2 + 1];
                    new_expressions[exp_counter + 6] = 2;
                    exp_counter += 7;
                    break;
                }
            }
        }
        if (exp_counter >= 7 * (len_el - 50)) {
            break;
        }
    }
    //printf("C_E %ld\n", exp_counter / 7);

    return exp_counter / 7;
}


__declspec(dllexport) int
get_new_expressions(unsigned char *threes_analyze, short *new_expressions,
                    short *full_three, char* exp_mask, int ta_len,
                    int len_ft, int len_el, int len_fk, int no_double, int start)
{
    int counter;
    int vals_8_one[8];
    int index;
    int exp_counter = 0;
    int vals_4_0[4];
    int vals_4_1[4];
    int vals_4_2[4];
    int val_8[24] = { 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1};
    int val_4[8] = { 0, 0, 0, 1, 1, 0, 1, 1};

    for (int i = 0; i < ta_len; i++) {
        for (int z = 0; z < 8; z++) {
            vals_8_one[z] = 0;
        }
        index = 0;
        counter = 0;
        for (int z = 1; z < 129; z *= 2) {
            if (threes_analyze[start + i] & z) {
                counter++;
            } else {
                vals_8_one[index] = 1;
            }
            index++;
        }
        if (counter == 1 && no_double == 1) {
            for (int z = 0; z < 8; z++) {
                if (vals_8_one[z] == 0) {
                    new_expressions[exp_counter] = val_8[z * 3];
                    new_expressions[exp_counter + 1] = val_8[z * 3 + 1];
                    new_expressions[exp_counter + 2] = val_8[z * 3 + 2];
                    new_expressions[exp_counter + 3] = full_three[i * 3];
                    new_expressions[exp_counter + 4] = full_three[i * 3 + 1];
                    new_expressions[exp_counter + 5] = full_three[i * 3 + 2];
                    new_expressions[exp_counter + 6] = 3;
                    exp_counter += 7;
                    break;
                }
            }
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
                    if (exp_mask[full_three[i * 3] * len_fk * 4 + full_three[i * 3 + 1] * 4 + val_4[z * 2] * 2 + val_4[z * 2 + 1]] == 0) {
                        new_expressions[exp_counter] = val_4[z * 2];
                        new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                        new_expressions[exp_counter + 3] = full_three[i * 3];
                        new_expressions[exp_counter + 4] = full_three[i * 3 + 1];
                        new_expressions[exp_counter + 6] = 2;
                        exp_counter += 7;
                        exp_mask[full_three[i * 3] * len_fk * 4 + full_three[i * 3 + 1] * 4 + val_4[z * 2] * 2 + val_4[z * 2 + 1]] = 1;
                    }
                }
                if (vals_4_1[z] == 0) {
                    if (exp_mask[full_three[i * 3] * len_fk * 4 + full_three[i * 3 + 2] * 4 + val_4[z * 2] * 2 + val_4[z * 2 + 1]] == 0) {
                        new_expressions[exp_counter] = val_4[z * 2];
                        new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                        new_expressions[exp_counter + 3] = full_three[i * 3];
                        new_expressions[exp_counter + 4] = full_three[i * 3 + 2];
                        new_expressions[exp_counter + 6] = 2;
                        exp_counter += 7;
                        exp_mask[full_three[i * 3] * len_fk * 4 + full_three[i * 3 + 2] * 4 + val_4[z * 2] * 2 + val_4[z * 2 + 1]] = 1;
                    }
                }
                if (vals_4_2[z] == 0) {
                    if (exp_mask[full_three[i * 3 + 1] * len_fk * 4 + full_three[i * 3 + 2] * 4 + val_4[z * 2] * 2 + val_4[z * 2 + 1]] == 0) {
                        new_expressions[exp_counter] = val_4[z * 2];
                        new_expressions[exp_counter + 1] = val_4[z * 2 + 1];
                        new_expressions[exp_counter + 3] = full_three[i * 3 + 1];
                        new_expressions[exp_counter + 4] = full_three[i * 3 + 2];
                        new_expressions[exp_counter + 6] = 2;
                        exp_counter += 7;
                        exp_mask[full_three[i * 3 + 1] * len_fk * 4 + full_three[i * 3 + 2] * 4 + val_4[z * 2] * 2 + val_4[z * 2 + 1]] = 1;
                    }
                }
            }
            if (exp_counter >= 7 * (len_el - 50)) {
                break;
            }
            //printf("C_E %ld\n", exp_counter);
        }
        if (exp_counter >= 7 * (len_el - 50)) {
            break;
        }
    }
    //printf("C_E %ld\n", exp_counter / 7);

    return exp_counter / 7;
}


__declspec(dllexport) int
get_new_indexes(int *new_indexes_tmp, short *new_expressions, short *expression_new,
                int exp_new_len, int ni_size, int *one_indexes,
                int *double_indexes, int *three_indexes)
{
    int is_new;
    int counter_ni = 0;
    int counter_one = 0;
    int counter_double = 0;
    int counter_three = 0;

    for (int exp_indx = 0; exp_indx < exp_new_len * 7; exp_indx += 7) {
        if (expression_new[exp_indx + 6] == 1) {
            one_indexes[counter_one++] = exp_indx;
        } else if (expression_new[exp_indx + 6] == 2) {
            double_indexes[counter_double++] = exp_indx;
        } else {
            three_indexes[counter_three++] = exp_indx;
        }
    }


    for (int new_indx = 0; new_indx < ni_size * 7; new_indx += 7) {
        if (new_expressions[new_indx] == -1) {
            break;
        }
        is_new = 1;
        if (new_expressions[new_indx + 6] > 0) {
            for (int exp_indx = 0; exp_indx < counter_one; exp_indx++) {
                for (int k = 0; k < new_expressions[new_indx + 6]; k++) {
                    if (expression_new[one_indexes[exp_indx]] == new_expressions[new_indx + k] &&
                        expression_new[one_indexes[exp_indx] + 3] == new_expressions[new_indx + 3 + k]) {
                        is_new = 0;
                        break;
                    }
                }
                if (is_new == 0) {
                    break;
                }
            }
        }
        if (is_new == 0) {
            continue;
        }
        if (new_expressions[new_indx + 6] > 1) {
            for (int exp_indx = 0; exp_indx < counter_double; exp_indx++) {
                for (int k = 0; k < new_expressions[new_indx + 6] - 1; k++) {
                    if (expression_new[double_indexes[exp_indx]] == new_expressions[new_indx + k] &&
                        expression_new[double_indexes[exp_indx] + 3] == new_expressions[new_indx + 3 + k]) {
                        for (int d = k + 1; d < new_expressions[new_indx + 6]; d++) {
                            if (expression_new[double_indexes[exp_indx] + 1] == new_expressions[new_indx + d] &&
                                expression_new[double_indexes[exp_indx] + 4] == new_expressions[new_indx + 3 + d]) {
                                is_new = 0;
                                break;
                            }
                        }
                    }
                    if (is_new == 0) {
                        break;
                    }
                }
                if (is_new == 0) {
                    break;
                }
            }
        }
        if (is_new == 0) {
            continue;
        }
        if (new_expressions[new_indx + 6] > 2) {
            for (int exp_indx = 0; exp_indx < counter_three; exp_indx++) {
                if (expression_new[three_indexes[exp_indx]] == new_expressions[new_indx] &&
                    expression_new[three_indexes[exp_indx] + 1] == new_expressions[new_indx + 1] &&
                    expression_new[three_indexes[exp_indx] + 2] == new_expressions[new_indx + 2] &&
                    expression_new[three_indexes[exp_indx] + 3] == new_expressions[new_indx + 3] &&
                    expression_new[three_indexes[exp_indx] + 4] == new_expressions[new_indx + 4] &&
                    expression_new[three_indexes[exp_indx] + 5] == new_expressions[new_indx + 5]) {
                    is_new = 0;
                    break;
                }
            }
        }
        if (is_new) {
            new_indexes_tmp[counter_ni++] = new_indx / 7;
        }
    }

    return counter_ni;
}


__declspec(dllexport) int
reduce_new_expressions(short *exp_new, int *rem_indexes, int len_en) {
    int double_exp[len_en];
    int de_index = 0;
    int re_index = 0;

    for (int i = 0; i < len_en; i++) {
        if (exp_new[i * 7 + 6] == 2) {
            double_exp[de_index++] = i;
        }
    }
    for (int i = 0; i < len_en; i++) {
        if (exp_new[i * 7 + 6] == 3) {
            for (int j = 0; j < de_index; j++) {
                if (exp_new[double_exp[j] * 7] == exp_new[i * 7] &&
                    exp_new[double_exp[j] * 7 + 1] == exp_new[i * 7 + 1] &&
                    exp_new[double_exp[j] * 7 + 3] == exp_new[i * 7 + 3] &&
                    exp_new[double_exp[j] * 7 + 4] == exp_new[i * 7 + 4] ||
                    exp_new[double_exp[j] * 7] == exp_new[i * 7] &&
                    exp_new[double_exp[j] * 7 + 1] == exp_new[i * 7 + 2] &&
                    exp_new[double_exp[j] * 7 + 3] == exp_new[i * 7 + 3] &&
                    exp_new[double_exp[j] * 7 + 4] == exp_new[i * 7 + 5] ||
                    exp_new[double_exp[j] * 7] == exp_new[i * 7 + 1] &&
                    exp_new[double_exp[j] * 7 + 1] == exp_new[i * 7 + 2] &&
                    exp_new[double_exp[j] * 7 + 3] == exp_new[i * 7 + 4] &&
                    exp_new[double_exp[j] * 7 + 4] == exp_new[i * 7 + 5]) {
                    rem_indexes[re_index++] = i;
                    break;
                }
            }
        }
    }

    return re_index;
}
