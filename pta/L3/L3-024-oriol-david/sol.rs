use std::io::{self, Read, Write};

#[derive(Clone, Copy)]
struct Pt { x: f64, y: f64 }

fn dis(a: Pt, b: Pt) -> f64 {
    let dx = a.x - b.x;
    let dy = a.y - b.y;
    (dx * dx + dy * dy).sqrt()
}

// 一条路线的总长度（从 st 出发依次访问 r）
fn route_len(st: Pt, r: &[usize], p: &[Pt]) -> f64 {
    let mut s = 0.0;
    let mut cur = st;
    for &x in r {
        s += dis(cur, p[x]);
        cur = p[x];
    }
    s
}

// 单条路线内的 2-opt
fn two_opt(st: Pt, r: &mut Vec<usize>, p: &[Pt]) {
    let mut improved = true;
    while improved {
        improved = false;
        let k = r.len();
        'outer: for i in 0..k {
            for j in (i + 1)..k {
                let prev = if i == 0 { st } else { p[r[i - 1]] };
                let mut olde = dis(prev, p[r[i]]);
                let mut newe = dis(prev, p[r[j]]);
                if j + 1 < k {
                    olde += dis(p[r[j]], p[r[j + 1]]);
                    newe += dis(p[r[i]], p[r[j + 1]]);
                }
                if newe + 1e-9 < olde {
                    r[i..=j].reverse();
                    improved = true;
                    break 'outer;
                }
            }
        }
    }
}

fn ins_cost(st: Pt, r: &[usize], pos: usize, x: usize, p: &[Pt]) -> f64 {
    let prev = if pos == 0 { st } else { p[r[pos - 1]] };
    if pos == r.len() {
        return dis(prev, p[x]);
    }
    let nxt = p[r[pos]];
    dis(prev, p[x]) + dis(p[x], nxt) - dis(prev, nxt)
}

fn len_after_remove(r: &[usize], st: Pt, idx: usize, p: &[Pt], cur_len: f64) -> f64 {
    let k = r.len();
    let prev = if idx == 0 { st } else { p[r[idx - 1]] };
    let cur = p[r[idx]];
    let mut olde = dis(prev, cur);
    let mut newe = 0.0;
    if idx + 1 < k {
        let nxt = p[r[idx + 1]];
        olde += dis(cur, nxt);
        newe += dis(prev, nxt);
    }
    cur_len - olde + newe
}

fn len_after_insert(r: &[usize], st: Pt, pos: usize, x: usize, p: &[Pt], cur_len: f64) -> f64 {
    let prev = if pos == 0 { st } else { p[r[pos - 1]] };
    if pos == r.len() {
        return cur_len + dis(prev, p[x]);
    }
    let nxt = p[r[pos]];
    cur_len - dis(prev, nxt) + dis(prev, p[x]) + dis(p[x], nxt)
}

fn len_after_replace(r: &[usize], st: Pt, pos: usize, x: usize, p: &[Pt], cur_len: f64) -> f64 {
    let prev = if pos == 0 { st } else { p[r[pos - 1]] };
    let oldp = p[r[pos]];
    let mut olde = dis(prev, oldp);
    let mut newe = dis(prev, p[x]);
    if pos + 1 < r.len() {
        let nxt = p[r[pos + 1]];
        olde += dis(oldp, nxt);
        newe += dis(p[x], nxt);
    }
    cur_len - olde + newe
}

#[derive(Clone)]
struct Sol {
    o: Vec<usize>,
    d: Vec<usize>,
    lo: f64,
    ld: f64,
}

impl Sol {
    fn new() -> Sol {
        Sol { o: Vec::new(), d: Vec::new(), lo: 0.0, ld: 0.0 }
    }
    fn mk(&self) -> f64 { self.lo.max(self.ld) }
    fn total(&self) -> f64 { self.lo + self.ld }
}

// 更优判定：先比 makespan，再比总长
fn better(m: f64, s: f64, bm: f64, bs: f64) -> bool {
    if m + 1e-9 < bm {
        return true;
    }
    if (m - bm).abs() <= 1e-9 && s + 1e-9 < bs {
        return true;
    }
    false
}

// 确定性 RNG（splitmix64）
struct Rng { s: u64 }
impl Rng {
    fn new(seed: u64) -> Rng { Rng { s: seed } }
    fn next_u64(&mut self) -> u64 {
        self.s = self.s.wrapping_add(0x9E37_79B9_7F4A_7C15);
        let mut z = self.s;
        z = (z ^ (z >> 30)).wrapping_mul(0xBF58_476D_1CE4_E5B9);
        z = (z ^ (z >> 27)).wrapping_mul(0x94D0_49BB_1331_11EB);
        z ^ (z >> 31)
    }
    fn below(&mut self, n: usize) -> usize {
        (self.next_u64() % n as u64) as usize
    }
    fn coin(&mut self) -> bool { self.next_u64() & 1 == 1 }
}

// 随机顺序 + 交错贪心插入得到初始解
fn build_init(p: &[Pt], so: Pt, sd: Pt, rng: &mut Rng) -> Sol {
    let mut ord: Vec<usize> = (0..20).collect();
    for i in (1..20).rev() {
        let j = rng.below(i + 1);
        ord.swap(i, j);
    }

    let mut a = Sol::new();
    for &x in &ord {
        let mut bm = 1e100;
        let mut bs = 1e100;
        let mut who: i32 = -1;
        let mut pos = 0usize;

        for q in 0..=a.o.len() {
            let nlo = a.lo + ins_cost(so, &a.o, q, x, p);
            let nm = nlo.max(a.ld);
            let ns = nlo + a.ld;
            if better(nm, ns, bm, bs) {
                bm = nm;
                bs = ns;
                who = 0;
                pos = q;
            }
        }
        for q in 0..=a.d.len() {
            let nld = a.ld + ins_cost(sd, &a.d, q, x, p);
            let nm = a.lo.max(nld);
            let ns = a.lo + nld;
            if better(nm, ns, bm, bs) {
                bm = nm;
                bs = ns;
                who = 1;
                pos = q;
            }
        }

        if who == 0 {
            a.o.insert(pos, x);
        } else {
            a.d.insert(pos, x);
        }
        a.lo = route_len(so, &a.o, p);
        a.ld = route_len(sd, &a.d, p);
    }
    a
}

// 局部搜索：2-opt + 跨路线单点搬移 + 跨路线交换 + 2-opt* 后缀交换
fn local_search(a: &mut Sol, p: &[Pt], so: Pt, sd: Pt) {
    two_opt(so, &mut a.o, p);
    two_opt(sd, &mut a.d, p);
    a.lo = route_len(so, &a.o, p);
    a.ld = route_len(sd, &a.d, p);

    let mut it = 0;
    loop {
        it += 1;
        if it > 400 {
            break;
        }
        let mut bm = a.mk();
        let mut bs = a.total();
        let mut typ: i32 = -1;
        let mut ai = 0usize;
        let mut ap = 0usize;
        let mut bj = 0usize;

        // O -> D 单点搬移
        let ko = a.o.len();
        for i in 0..ko {
            let nlo = len_after_remove(&a.o, so, i, p, a.lo);
            let kd = a.d.len();
            for q in 0..=kd {
                let nld = len_after_insert(&a.d, sd, q, a.o[i], p, a.ld);
                let nm = nlo.max(nld);
                let ns = nlo + nld;
                if better(nm, ns, bm, bs) {
                    bm = nm;
                    bs = ns;
                    typ = 0;
                    ai = i;
                    ap = q;
                }
            }
        }
        // D -> O 单点搬移
        let kd = a.d.len();
        for j in 0..kd {
            let nld = len_after_remove(&a.d, sd, j, p, a.ld);
            let ko2 = a.o.len();
            for q in 0..=ko2 {
                let nlo = len_after_insert(&a.o, so, q, a.d[j], p, a.lo);
                let nm = nlo.max(nld);
                let ns = nlo + nld;
                if better(nm, ns, bm, bs) {
                    bm = nm;
                    bs = ns;
                    typ = 1;
                    ai = j;
                    ap = q;
                }
            }
        }
        // 跨路线单点交换
        let ko3 = a.o.len();
        let kd3 = a.d.len();
        for i in 0..ko3 {
            for j in 0..kd3 {
                let nlo = len_after_replace(&a.o, so, i, a.d[j], p, a.lo);
                let nld = len_after_replace(&a.d, sd, j, a.o[i], p, a.ld);
                let nm = nlo.max(nld);
                let ns = nlo + nld;
                if better(nm, ns, bm, bs) {
                    bm = nm;
                    bs = ns;
                    typ = 2;
                    ai = i;
                    bj = j;
                }
            }
        }

        // 2-opt*：交换两条路线的后缀，用前缀/后缀和 O(1) 计算新长度
        let ko = a.o.len();
        let kd = a.d.len();
        let mut pre_o = vec![0.0f64; ko + 1];
        let mut suf_o = vec![0.0f64; ko + 1];
        let mut pre_d = vec![0.0f64; kd + 1];
        let mut suf_d = vec![0.0f64; kd + 1];
        for i in 0..ko {
            let prev = if i == 0 { so } else { p[a.o[i - 1]] };
            pre_o[i + 1] = pre_o[i] + dis(prev, p[a.o[i]]);
        }
        for i in (0..ko).rev() {
            suf_o[i] = suf_o[i + 1] + if i + 1 < ko { dis(p[a.o[i]], p[a.o[i + 1]]) } else { 0.0 };
        }
        for j in 0..kd {
            let prev = if j == 0 { sd } else { p[a.d[j - 1]] };
            pre_d[j + 1] = pre_d[j] + dis(prev, p[a.d[j]]);
        }
        for j in (0..kd).rev() {
            suf_d[j] = suf_d[j + 1] + if j + 1 < kd { dis(p[a.d[j]], p[a.d[j + 1]]) } else { 0.0 };
        }

        for i in 0..=ko {
            for j in 0..=kd {
                if (i == ko && j == kd) || (i == 0 && j == 0) {
                    continue;
                }
                let nlo = if j == kd {
                    pre_o[i]
                } else {
                    let last = if i == 0 { so } else { p[a.o[i - 1]] };
                    pre_o[i] + dis(last, p[a.d[j]]) + suf_d[j]
                };
                let nld = if i == ko {
                    pre_d[j]
                } else {
                    let last = if j == 0 { sd } else { p[a.d[j - 1]] };
                    pre_d[j] + dis(last, p[a.o[i]]) + suf_o[i]
                };
                let nm = nlo.max(nld);
                let ns = nlo + nld;
                if better(nm, ns, bm, bs) {
                    bm = nm;
                    bs = ns;
                    typ = 3;
                    ai = i;
                    bj = j;
                }
            }
        }

        if typ == -1 {
            break;
        }

        match typ {
            0 => {
                let x = a.o.remove(ai);
                a.d.insert(ap, x);
            }
            1 => {
                let x = a.d.remove(ai);
                a.o.insert(ap, x);
            }
            2 => {
                let tmp = a.o[ai];
                a.o[ai] = a.d[bj];
                a.d[bj] = tmp;
            }
            _ => {
                let mut no: Vec<usize> = a.o[..ai].to_vec();
                no.extend_from_slice(&a.d[bj..]);
                let mut nd: Vec<usize> = a.d[..bj].to_vec();
                nd.extend_from_slice(&a.o[ai..]);
                a.o = no;
                a.d = nd;
            }
        }

        two_opt(so, &mut a.o, p);
        two_opt(sd, &mut a.d, p);
        a.lo = route_len(so, &a.o, p);
        a.ld = route_len(sd, &a.d, p);
    }
}

// ILS 扰动：反转子段 / 跨路线搬一点 / 跨路线交换一点
fn perturb(a: &mut Sol, rng: &mut Rng) {
    let mode = rng.below(3);
    if mode == 0 {
        let use_o = rng.coin();
        let k = if use_o { a.o.len() } else { a.d.len() };
        if k >= 4 {
            let mut i = rng.below(k);
            let mut j = rng.below(k);
            if i > j {
                std::mem::swap(&mut i, &mut j);
            }
            if i < j {
                if use_o {
                    a.o[i..=j].reverse();
                } else {
                    a.d[i..=j].reverse();
                }
            }
        }
    } else if mode == 1 {
        if a.o.len() > 1 {
            let i = rng.below(a.o.len());
            let x = a.o.remove(i);
            let q = rng.below(a.d.len() + 1);
            a.d.insert(q, x);
        }
    } else if !a.o.is_empty() && !a.d.is_empty() {
        let i = rng.below(a.o.len());
        let j = rng.below(a.d.len());
        let tmp = a.o[i];
        a.o[i] = a.d[j];
        a.d[j] = tmp;
    }
}

fn main() {
    let mut input = String::new();
    io::stdin().read_to_string(&mut input).unwrap();
    let mut toks = input.split_whitespace();
    let t: usize = toks.next().unwrap().parse().unwrap();
    let mut rng = Rng::new(1234567);

    let stdout = io::stdout();
    let mut w = io::BufWriter::new(stdout.lock());

    for _ in 0..t {
        let mut groups = vec![vec![Pt { x: 0.0, y: 0.0 }; 20]; 20];
        for g in 0..20 {
            for i in 0..20 {
                let x: f64 = toks.next().unwrap().parse().unwrap();
                let y: f64 = toks.next().unwrap().parse().unwrap();
                groups[g][i] = Pt { x, y };
            }
        }

        let mut so = Pt { x: 7.0, y: 7.0 };
        let mut sd = Pt { x: 8.0, y: 8.0 };
        let mut ans: Vec<Sol> = Vec::with_capacity(20);

        for g in 0..20 {
            let mut best = Sol::new();
            best.lo = 1e100;
            best.ld = 1e100;

            // 多组随机重启
            for _ in 0..32 {
                let mut cur = build_init(&groups[g], so, sd, &mut rng);
                local_search(&mut cur, &groups[g], so, sd);
                if better(cur.mk(), cur.total(), best.mk(), best.total()) {
                    best = cur;
                }
            }
            // 迭代局部搜索
            for _ in 0..32 {
                let mut cand = best.clone();
                perturb(&mut cand, &mut rng);
                local_search(&mut cand, &groups[g], so, sd);
                if better(cand.mk(), cand.total(), best.mk(), best.total()) {
                    best = cand;
                }
            }

            // 下一组从本组两人的终点出发
            if let Some(&last) = best.o.last() {
                so = groups[g][last];
            }
            if let Some(&last) = best.d.last() {
                sd = groups[g][last];
            }
            ans.push(best);
        }

        writeln!(w, "{}", 20).unwrap();
        for s in &ans {
            writeln!(w, "{} {}", s.o.len(), s.d.len()).unwrap();
            for (i, &x) in s.o.iter().enumerate() {
                if i > 0 {
                    write!(w, " ").unwrap();
                }
                write!(w, "{}", x).unwrap();
            }
            writeln!(w).unwrap();
            for (i, &x) in s.d.iter().enumerate() {
                if i > 0 {
                    write!(w, " ").unwrap();
                }
                write!(w, "{}", x).unwrap();
            }
            writeln!(w).unwrap();
        }
    }
}
