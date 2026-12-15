struct Dice {
    unsigned x=7781903;
    int operator()(int bound){
        x^=x<<13;x^=x>>17;x^=x<<5;
        return (uint64_t(x)*bound)>>32;
    }
};
