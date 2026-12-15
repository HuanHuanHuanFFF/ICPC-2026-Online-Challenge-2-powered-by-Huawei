namespace bench {
double start;
long long roots,states,accepted,totalDepth,applied,target;
bool more(double until){return target>0?roots<target:elapsed()<until;}
#ifdef PROFILE_13
struct Meter {
    long long nodes,tests[2],bridges,kept,priced,banned,checked,closed,viable,useful,either;
};
Meter counts[4][5],*meter;
bool profile;
int phase;
double floor,finish;
#endif
}
