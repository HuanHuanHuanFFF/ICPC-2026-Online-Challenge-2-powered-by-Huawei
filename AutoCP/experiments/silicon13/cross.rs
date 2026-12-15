#[cfg(perf_cross)]
fn main(){
    let argv=std::env::args().collect::<Vec<_>>();
    let mut rng=Random(argv[1].parse().unwrap());
    let count:usize=argv[2].parse().unwrap();
    let mut p=read();p.tighten();
    let mut s=Route::empty();
    for i in 1..=p.n{s.a[i]=argv[i+2].parse().unwrap()}
    assert!(s.measure(&p)&&s.c<=p.b);
    let mut m=Map::index(&s,&p);
    let tab=Prices::new(&p,&s);
    let mut arms=[[Arm::default();N];2];
    let mut sig=0_u64;let start=Instant::now();
    for _ in 0..count{
        tab.twin(&p,&mut s,&mut m,3.5,&mut rng,&mut arms);
        sig=sig.wrapping_mul(13331).wrapping_add(rng.0).wrapping_add(s.c as u64).wrapping_add(s.g as u64).wrapping_add(s.r as u64);
    }
    let dt=start.elapsed().as_secs_f64();
    for j in 1..=p.n{sig=sig.wrapping_mul(13331).wrapping_add(s.at(j) as u64)}
    println!("{} {} {} {} {} {}",sig,s.c,s.g,s.r,rng.0,dt);
}
