//
// Created by Jeannot on 22/11/2026.
//

#ifndef C_EULER_ORBIT_H
#define C_EULER_ORBIT_H
typedef int8_t typeRemCov ;
typedef unsigned long long u64;


#define nbPairs 28
#define nbTriplets 56


typedef typeRemCov remT_Type[nbRemT][3];
typedef int64_t hashCov ;

/************************* structures **********************************/

typedef struct {
    int nh ;
    int np ;
    int period ;
    u64 total ;
} jobs_usage;

typedef struct {
    typeRemCov pairs[nbTriplets] ;        // paire choisie pour chaque triplet (MAXT pour ST1, SIZE_W1 pour ST2)
    int16_t weight;                 //ponderation
} Leaf;

typedef struct {
    typeRemCov cov[nbPairs];        // pour chaque paire (28) nombre de choix (0,1,2)
    u64 weight ;        //ponderation
} HashLeaf;

typedef struct {
    typeRemCov recip_tri[nbTriplets] ;
    typeRemCov direct_pair[nbTriplets]  ;
}Perm;
typedef struct {
    typeRemCov nbT;
    int nbPerm;                          // nbT : nombre de triplets, nbPerm : nombre de permutations.
    const typeRemCov *W;                       // liste des triplets (invariant)
    typeRemCov cov[nbPairs];                        // couverture des paires
    typeRemCov curPair[nbTriplets];
    Leaf *leafs; long nleaf, cap;
    long wAssign;                       // poids total du developpement
    int killer;
    Perm Pe[NBPERM1] ;
} Stage;

typedef struct {
    hashCov key ;
    u64 cnt ;
} hash_element;

typedef struct {
    hashCov key ;
    u64 weight ;
} k_element ;

typedef struct {
    k_element *tb ;
    int nbKey ;
} key_tb ;

typedef struct {
    const Stage *ST1 ;
    key_tb ktb1 ;
    const Stage *ST2 ;
    key_tb ktb2 ;
    key_tb ketb ;
} all_key_tb ;

typedef struct {
    const Stage *ST1 ;
    key_tb ktb1 ;
    const Stage *ST2 ;
    key_tb ktb2 ;
    int32_t nbKeyDev ;
} ST_key_tb ;


static void init_basic(void) ;
static Stage * build_ST1(void) ;
static Stage * build_ST2(void) ;
static Stage *stage_build(Stage * S,int perms[][8]) ;
static void stage_phase1(Stage *S) ;
remT_Type * build_remT(const Stage *ST1,const Stage *ST2) ;
static const typeRemCov *   build_rem0(const remT_Type * remT) ;

static void check_sum(long nb_key,char *name_fp ) ;
static void print_info(FILE * fout,all_key_tb all_tb) ;
static void compute_sample( int K,const typeRemCov *rem0,const Stage *ST1,const Stage *ST2) ;

static int gen_group(int lo, int m, int perms[][8]) ;
static int gen_pair_group(int lo, int m, int perms[][8]) ;
static all_key_tb compute_merge_dev(const typeRemCov *rem0,const Stage *ST1,const Stage *ST2) ;
static void compute_jobs( const char *fileName,const typeRemCov *rem0const,all_key_tb all_tb) ;

static void stage_dfs(Stage *S, int j ) ;
static void stage_leaf(Stage *S) ;


#endif //C_EULER_ORBIT_H
