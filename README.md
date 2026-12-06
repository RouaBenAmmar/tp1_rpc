# TP1 RPC - Prime Numbers

## Question 1
```bash
rpcgen -C PrimeNb.x
```
Résultat : génération de `PrimeNb.h`, `PrimeNb_xdr.c`, `PrimeNb_clnt.c` et `PrimeNb_svc.c`.

## Question 2
```bash
mkdir -p RPC_server
gcc -Wall -g -I/usr/include/tirpc prime_server.c PrimeNb_svc.c PrimeNb_xdr.c -o RPC_server/prime_server -ltirpc -lm
```
Résultat :
```text
PrimeNb_xdr.c: In function ‘xdr_Boolean’:
PrimeNb_xdr.c:11:27: warning: unused variable ‘buf’ [-Wunused-variable]
   11 |         register int32_t *buf;
      |                           ^~~
PrimeNb_xdr.c: In function ‘xdr_range_in’:
PrimeNb_xdr.c:21:27: warning: unused variable ‘buf’ [-Wunused-variable]
   21 |         register int32_t *buf;
      |                           ^~~
PrimeNb_xdr.c: In function ‘xdr_prime_list’:
PrimeNb_xdr.c:33:27: warning: unused variable ‘buf’ [-Wunused-variable]
   33 |         register int32_t *buf;
      |                           ^~~
```

## Question 3
```bash
rpcinfo -p
```
Résultat :
```text
   program vers proto   port  service
    100000    4   tcp    111  portmapper
    100000    3   tcp    111  portmapper
    100000    2   tcp    111  portmapper
    100000    4   udp    111  portmapper
    100000    3   udp    111  portmapper
    100000    2   udp    111  portmapper
 536871203    1   udp  50368
 536871203    1   tcp  59337
```

## Question 4
```bash
gcc -Wall -g -I/usr/include/tirpc prime_client_.c PrimeNb_clnt.c PrimeNb_xdr.c -o prime_client -ltirpc
./prime_client localhost
```
Résultat :
```text
ISPRIME(29) = 1
RANGEPRIME([10, 30]) : 11, 13, 17, 19, 23, 29
```

```bash
hostname -I
```
Résultat :
```text
172.24.215.199 172.17.0.1
```

```bash
./prime_client 172.24.215.199
```
Résultat :
```text
ISPRIME(29) = 1
RANGEPRIME([10, 30]) : 11, 13, 17, 19, 23, 29
```

## Question 5
```bash
rpcgen -C PrimeNb.x
pkill prime_server 2>/dev/null || true
gcc -Wall -g -I/usr/include/tirpc prime_server.c PrimeNb_svc.c PrimeNb_xdr.c -o RPC_server/prime_server -ltirpc -lm
cd RPC_server && ./prime_server &
cd /mnt/c/Users/rouaa/tp1_rpc
gcc -Wall -g -I/usr/include/tirpc prime_client_.c PrimeNb_clnt.c PrimeNb_xdr.c -o prime_client -ltirpc
./prime_client 172.24.215.199 &
./prime_client 172.24.215.199
```
Résultat :
```text
ISPRIME(29) = 1
RANGEPRIME([10, 30]) : 11, 13, 17, 19, 23, 29
FIRSTPRIME(10) : 2, 3, 5, 7, 11, 13, 17, 19, 23, 29
ISPRIME(29) = 1
RANGEPRIME([10, 30]) : 11, 13, 17, 19, 23, 29
FIRSTPRIME(10) : 2, 3, 5, 7, 11, 13, 17, 19, 23, 29
```