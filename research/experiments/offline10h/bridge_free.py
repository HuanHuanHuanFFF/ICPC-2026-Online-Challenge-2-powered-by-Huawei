"""Blind exact comparator for the prefix-energy test. Run one serial child at a time."""
import strand
import sys
if __name__=='__main__':
    cases=[x for x in strand.dev() if '-free' in x]
    strand.execute_strand('t22unfiltered',cases[:int(sys.argv[1])],'any',timeout=1050)
