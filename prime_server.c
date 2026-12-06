#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <rpc/rpc.h>
#include "PrimeNb.h"

static int est_premier(long n) {
    if (n <= 1) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    long limite = (long)sqrt((double)n);
    for (long i = 3; i <= limite; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

void *calnull_1_svc(void *argp, struct svc_req *rqstp) {
    static char dummy;
    return (void *)&dummy;
}

Boolean *isprime_1_svc(long *argp, struct svc_req *rqstp) {
    static Boolean res;
    res = est_premier(*argp) ? 1 : 0;
    return &res;
}

prime_list *rangeprime_1_svc(range_in *argp, struct svc_req *rqstp) {
    static prime_list res;
    if (res.prime_list_val != NULL) {
        free(res.prime_list_val);
        res.prime_list_val = NULL;
    }
    res.prime_list_len = 0;

    long min_v = argp->min_val;
    long max_v = argp->max_val;
    if (max_v >= min_v && max_v >= 2) {
        long debut = (min_v < 2) ? 2 : min_v;
        long *tmp = (long *)malloc((size_t)(max_v - debut + 1) * sizeof(long));
        u_int k = 0;
        for (long x = debut; x <= max_v; x++) {
            if (est_premier(x)) tmp[k++] = x;
        }
        res.prime_list_len = k;
        if (k > 0) {
            res.prime_list_val = (long *)malloc((size_t)k * sizeof(long));
            memcpy(res.prime_list_val, tmp, (size_t)k * sizeof(long));
        }
        free(tmp);
    }
    return &res;
}

// question 5
void *calnull_2_svc(void *argp, struct svc_req *rqstp) {
    return calnull_1_svc(argp, rqstp);
}

Boolean *isprime_2_svc(long *argp, struct svc_req *rqstp) {
    return isprime_1_svc(argp, rqstp);
}

prime_list *rangeprime_2_svc(range_in *argp, struct svc_req *rqstp) {
    return rangeprime_1_svc(argp, rqstp);
}

prime_list *firstprime_2_svc(long *argp, struct svc_req *rqstp) {
    static prime_list res = {0, NULL};
    long n = *argp;

    if (res.prime_list_val != NULL) {
        free(res.prime_list_val);
        res.prime_list_val = NULL;
    }
    res.prime_list_len = 0;

    if (n > 0) {
        res.prime_list_val = (long *)malloc((size_t)n * sizeof(long));
        u_int trouves = 0;
        long candidat = 2;
        while ((long)trouves < n) {
            if (est_premier(candidat)) {
                res.prime_list_val[trouves++] = candidat;
            }
            candidat++;
        }
        res.prime_list_len = trouves;
    }
    return &res;
}