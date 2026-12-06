#include <stdio.h>
#include <stdlib.h>
#include <rpc/rpc.h>
#include "PrimeNb.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <host_serveur>\n", argv[0]);
        return 1;
    }

    /* --- Version 1 --- */
    CLIENT *clnt = clnt_create(argv[1], PRIME_PROG, PRIME_VERS_ONE, "tcp");
    if (clnt == NULL) {
        clnt_pcreateerror(argv[1]);
        return 1;
    }

    long n = 29;
    Boolean *r1 = isprime_1(&n, clnt);
    if (r1 == NULL) {
        clnt_perror(clnt, "isprime_1");
    } else {
        printf("ISPRIME(%ld) = %d\n", n, *r1);
    }

    range_in rng = {10, 30};
    prime_list *r2 = rangeprime_1(&rng, clnt);
    if (r2 == NULL) {
        clnt_perror(clnt, "rangeprime_1");
    } else {
        printf("RANGEPRIME([%ld, %ld]) : ", rng.min_val, rng.max_val);
        for (u_int i = 0; i < r2->prime_list_len; i++) {
            printf("%ld%s", r2->prime_list_val[i],
                   (i + 1 < r2->prime_list_len) ? ", " : "\n");
        }
        clnt_freeres(clnt, (xdrproc_t)xdr_prime_list, (char *)r2);
    }

    clnt_destroy(clnt);

    /* --- Version 2 (Question 5) --- */
    CLIENT *clnt2 = clnt_create(argv[1], PRIME_PROG, PRIME_VERS_TWO, "tcp");
    if (clnt2 == NULL) {
        clnt_pcreateerror(argv[1]);
        return 1;
    }

    long n_first = 10;
    prime_list *r3 = firstprime_2(&n_first, clnt2);
    if (r3 == NULL) {
        clnt_perror(clnt2, "firstprime_2");
    } else {
        printf("FIRSTPRIME(%ld) : ", n_first);
        for (u_int i = 0; i < r3->prime_list_len; i++) {
            printf("%ld%s", r3->prime_list_val[i],
                   (i + 1 < r3->prime_list_len) ? ", " : "\n");
        }
        clnt_freeres(clnt2, (xdrproc_t)xdr_prime_list, (char *)r3);
    }

    clnt_destroy(clnt2);
    return 0;
}