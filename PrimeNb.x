/* PrimeNb.x : spécification RPCL */
typedef int Boolean;

struct range_in {
    long min_val;
    long max_val;
};

typedef long prime_list<>;

program PRIME_PROG {
    version PRIME_VERS_ONE {
        void CALNULL(void) = 0;
        Boolean ISPRIME(long n) = 1;
        prime_list RANGEPRIME(range_in bornes) = 2;
    } = 1;

    version PRIME_VERS_TWO {
        void CALNULL(void) = 0;
        Boolean ISPRIME(long n) = 1;
        prime_list RANGEPRIME(range_in bornes) = 2;
        prime_list FIRSTPRIME(long n) = 3;
    } = 2;
} = 0x20000123;