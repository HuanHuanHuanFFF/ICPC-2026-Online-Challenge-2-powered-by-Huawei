"""T22b. Keep the four unconstrained instances separate."""
import strand
if __name__=='__main__':
    strand.execute_strand('t22b',[c for c in strand.dev() if '-free' not in c],'any',timeout=150)
