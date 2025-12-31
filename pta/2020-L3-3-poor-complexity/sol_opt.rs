// L3-3 可怜的复杂度 —— 优化版 Rust 对照实现
//
// 与 sol_opt.cpp 同一套容斥 DP 与优化：
//   * 按 k 复用状态自动机；
//   * 单次出现的窗口直接贡献 m^n；
//   * d >= k 的转移用前缀和；
//   * DP 内层不再乘 invpow，最后按最终等价类数统一修正。
//
// 编译：rustc -O sol_opt.rs -o sol_opt_rs
use std::io::Read;

const MOD: i64 = 998244353;
const MODI: i32 = 998244353;
const MAXN: usize = 105;
const MAXT: usize = 105;
const MAXST: usize = 336;

fn mod_pow(mut a: i64, mut e: i64) -> i64 {
    let mut r = 1i64;
    a %= MOD;
    while e > 0 {
        if e & 1 == 1 {
            r = r * a % MOD;
        }
        a = a * a % MOD;
        e >>= 1;
    }
    r
}

struct Pool {
    k: usize,
    data: Vec<u8>,
    classes: Vec<u8>,
    to: Vec<Vec<i16>>,
    hsize: usize,
    hkey: Vec<u32>,
    hval: Vec<i32>,
}

impl Pool {
    fn new(k: usize) -> Self {
        let hsize = 64;
        Pool {
            k,
            data: Vec::new(),
            classes: Vec::new(),
            to: (0..k).map(|_| Vec::new()).collect(),
            hsize,
            hkey: vec![0; hsize],
            hval: vec![-1; hsize],
        }
    }

    fn hash_state(&self, v: &[u8]) -> u32 {
        let mut h = 2166136261u32 ^ (self.k as u32);
        let mut i = 0usize;
        while i + 8 <= self.k {
            let mut x: u64 = 0;
            for j in 0..8 {
                x |= (v[i + j] as u64) << (8 * j);
            }
            h ^= x as u32;
            h = h.wrapping_mul(16777619);
            h ^= h >> 15;
            h ^= (x >> 32) as u32;
            h = h.wrapping_mul(16777619);
            h ^= h >> 13;
            i += 8;
        }
        if i < self.k {
            let mut x: u64 = 0;
            for j in 0..(self.k - i) {
                x |= (v[i + j] as u64) << (8 * j);
            }
            h ^= x as u32;
            h = h.wrapping_mul(16777619);
            h ^= h >> 16;
        }
        h
    }

    fn state(&self, sid: usize) -> &[u8] {
        let p = sid * self.k;
        &self.data[p..p + self.k]
    }

    fn rehash(&mut self, ns: usize) {
        self.hsize = ns;
        self.hkey.clear();
        self.hkey.resize(ns, 0);
        self.hval.clear();
        self.hval.resize(ns, -1);
        let mask = self.hsize - 1;
        let cnt = self.classes.len();
        for sid in 0..cnt {
            let h = self.hash_state(self.state(sid));
            let mut p = (h as usize) & mask;
            while self.hval[p] != -1 {
                p = (p + 1) & mask;
            }
            self.hkey[p] = h;
            self.hval[p] = sid as i32;
        }
    }

    fn add(&mut self, v: &[u8]) -> usize {
        let h = self.hash_state(v);
        let mask = self.hsize - 1;
        let mut p = (h as usize) & mask;

        while self.hval[p] != -1 {
            if self.hkey[p] == h {
                let sid = self.hval[p] as usize;
                if self.state(sid) == v {
                    return sid;
                }
            }
            p = (p + 1) & mask;
        }

        let sid = self.classes.len();
        let mut c = 0u8;
        for &ch in v.iter() {
            c = c.max(ch + 1);
        }

        self.data.extend_from_slice(v);
        self.classes.push(c);
        for vec in self.to.iter_mut() {
            vec.push(-1);
        }

        if (sid + 1) * 10 >= self.hsize * 7 {
            self.rehash(self.hsize * 2);
        } else {
            self.hkey[p] = h;
            self.hval[p] = sid as i32;
        }
        sid
    }

    fn discrete(&mut self) -> usize {
        let mut buf = [0u8; MAXN];
        for i in 0..self.k {
            buf[i] = i as u8;
        }
        self.add(&buf[..self.k])
    }

    fn go(&mut self, sid: usize, d: usize) -> usize {
        if d == 0 || d >= self.k {
            return sid;
        }
        let cached = self.to[d][sid];
        if cached != -1 {
            return cached as usize;
        }

        let k = self.k;
        let mut s = [0u8; MAXN];
        s[..k].copy_from_slice(self.state(sid));

        let mut par = [0usize; MAXN];
        for r in 0..d {
            par[r] = r;
        }

        fn find(par: &mut [usize], mut x: usize) -> usize {
            while par[x] != x {
                par[x] = par[par[x]];
                x = par[x];
            }
            x
        }

        let mut first_res = [-1i32; MAXN];
        let mut r = 0usize;
        for i in 0..k {
            let l = s[i] as usize;
            if first_res[l] == -1 {
                first_res[l] = r as i32;
            } else {
                let a = find(&mut par, first_res[l] as usize);
                let b = find(&mut par, r);
                if a != b {
                    par[a] = b;
                }
            }
            r += 1;
            if r == d {
                r = 0;
            }
        }

        let mut root_label = [-1i32; MAXN];
        let mut lab = [0u8; MAXN];
        let mut cnt = 0i32;
        for r in 0..d {
            let root = find(&mut par, r);
            if root_label[root] == -1 {
                root_label[root] = cnt;
                cnt += 1;
            }
            lab[r] = root_label[root] as u8;
        }

        let mut buf = [0u8; MAXN];
        let mut r = 0usize;
        for i in 0..k {
            buf[i] = lab[r];
            r += 1;
            if r == d {
                r = 0;
            }
        }

        let nid = self.add(&buf[..k]);
        self.to[d][sid] = nid as i16;
        nid
    }

    fn shrink(&mut self) {
        self.data.shrink_to_fit();
        self.classes.shrink_to_fit();
        for v in self.to.iter_mut() {
            v.shrink_to_fit();
        }
        self.hkey.shrink_to_fit();
        self.hval.shrink_to_fit();
    }
}

struct Dp {
    dp: Vec<i32>,
    seen: Vec<u16>,
    active: Vec<u16>,
    active_cnt: Vec<usize>,

    pre_s: Vec<i32>,
    pre_seen: Vec<u16>,
    pre_act: Vec<u16>,
    pre_cnt: Vec<usize>,
}

impl Dp {
    fn new() -> Self {
        Dp {
            dp: vec![0; 2 * MAXT * MAXST],
            seen: vec![0; 2 * MAXT * MAXST],
            active: vec![0; 2 * MAXT * MAXST],
            active_cnt: vec![0; 2 * MAXT],
            pre_s: vec![0; 2 * MAXST],
            pre_seen: vec![0; 2 * MAXST],
            pre_act: vec![0; 2 * MAXST],
            pre_cnt: vec![0; 2],
        }
    }

    fn reset(&mut self, t: usize) {
        self.pre_cnt[0] = 0;
        self.pre_cnt[1] = 0;
        for p in 0..2 {
            for j in 0..t {
                self.active_cnt[p * MAXT + j] = 0;
            }
        }
    }

    fn add_cell(&mut self, epoch: u16, p: usize, j: usize, st: usize, v: i32) {
        let row = p * MAXT + j;
        let idx = row * MAXST + st;
        if self.seen[idx] != epoch {
            self.seen[idx] = epoch;
            self.dp[idx] = v;
            let ac = self.active_cnt[row];
            self.active[row * MAXST + ac] = st as u16;
            self.active_cnt[row] = ac + 1;
        } else {
            let mut z = self.dp[idx] + v;
            if z >= MODI {
                z -= MODI;
            }
            self.dp[idx] = z;
        }
    }

    fn pre_add(&mut self, epoch: u16, p: usize, st: usize, v: i32) {
        let idx = p * MAXST + st;
        if self.pre_seen[idx] != epoch {
            self.pre_seen[idx] = epoch;
            self.pre_s[idx] = v;
            let c = self.pre_cnt[p];
            self.pre_act[p * MAXST + c] = st as u16;
            self.pre_cnt[p] = c + 1;
        } else {
            let mut z = self.pre_s[idx] + v;
            if z >= MODI {
                z -= MODI;
            }
            self.pre_s[idx] = z;
        }
    }
}

fn main() {
    let mut input = String::new();
    std::io::stdin().read_to_string(&mut input).unwrap();
    let mut it = input.split_whitespace();

    let t: usize = it.next().unwrap().parse().unwrap();

    let mut pools: Vec<Option<Pool>> = (0..MAXN).map(|_| None).collect();
    let mut pool_init = vec![-1i32; MAXN];

    let mut dp = Dp::new();
    let mut epoch: u16 = 0;

    let mut out = Vec::new();

    for _ in 0..t {
        let n: usize = it.next().unwrap().parse().unwrap();
        let m: i64 = it.next().unwrap().parse().unwrap();
        let mut x = vec![0i32; n];
        for i in 0..n {
            x[i] = it.next().unwrap().parse().unwrap();
        }

        let mm = m % MOD;
        if mm == 0 {
            out.push("0".to_string());
            continue;
        }

        let mut powm = vec![1i64; n + 2];
        let mut invpow = vec![1i64; n + 2];
        let invm = mod_pow(mm, MOD - 2);
        for i in 1..=n + 1 {
            powm[i] = powm[i - 1] * mm % MOD;
            invpow[i] = invpow[i - 1] * invm % MOD;
        }

        let mut ans: i32 = 0;

        for k in 1..=n {
            let cnt = n - k + 1;
            let mut ord: Vec<usize> = (0..cnt).collect();
            ord.sort_by(|&a, &b| {
                x[a..a + k].cmp(&x[b..b + k]).then(a.cmp(&b))
            });

            if pools[k].is_none() {
                pools[k] = Some(Pool::new(k));
            }
            let pool = pools[k].as_mut().unwrap();

            if pool_init[k] == -1 {
                let v = pool.discrete();
                pool_init[k] = v as i32;
            }
            let init = pool_init[k] as usize;

            let mut l = 0usize;
            while l < cnt {
                let mut r = l + 1;
                while r < cnt && x[ord[l]..ord[l] + k] == x[ord[r]..ord[r] + k] {
                    r += 1;
                }

                let group_t = r - l;
                if group_t == 1 {
                    ans += powm[n] as i32;
                    if ans >= MODI {
                        ans -= MODI;
                    }
                    l = r;
                    continue;
                }

                let mut occ: Vec<usize> = ord[l..r].to_vec();
                occ.sort_unstable();

                epoch = epoch.wrapping_add(1);
                dp.reset(group_t);

                let iloc = init;

                let mut ptr = 0usize;
                for j in 0..group_t {
                    dp.add_cell(epoch, 1, j, iloc, powm[occ[j] + k] as i32);

                    while ptr < j && occ[ptr] + k <= occ[j] {
                        let inv_left = invpow[occ[ptr]];
                        for p in 0..2 {
                            let row = p * MAXT + ptr;
                            let ac = dp.active_cnt[row];
                            for z in 0..ac {
                                let st = dp.active[row * MAXST + z] as usize;
                                let val = dp.dp[row * MAXST + st];
                                if val == 0 {
                                    continue;
                                }
                                let nv = (val as i64 * inv_left % MOD) as i32;
                                dp.pre_add(epoch, p, st, nv);
                            }
                        }
                        ptr += 1;
                    }

                    if ptr > 0 {
                        let fac = powm[occ[j] - k];
                        for q in 0..2 {
                            let p = q ^ 1;
                            let pc = dp.pre_cnt[q];
                            for z in 0..pc {
                                let st = dp.pre_act[q * MAXST + z] as usize;
                                let val = dp.pre_s[q * MAXST + st];
                                if val == 0 {
                                    continue;
                                }
                                let mut nv = (val as i64 * fac % MOD) as i32;
                                if nv != 0 {
                                    nv = MODI - nv;
                                }
                                dp.add_cell(epoch, p, j, st, nv);
                            }
                        }
                    }

                    for i in (0..j).rev() {
                        let d = occ[j] - occ[i];
                        if d >= k {
                            break;
                        }

                        for q in 0..2 {
                            let src_row = q * MAXT + i;
                            let ac = dp.active_cnt[src_row];
                            if ac == 0 {
                                continue;
                            }
                            let p = q ^ 1;

                            for z in 0..ac {
                                let st = dp.active[src_row * MAXST + z] as usize;
                                let val = dp.dp[src_row * MAXST + st];
                                if val == 0 {
                                    continue;
                                }

                                let mut nid = pool.to[d][st];
                                if nid == -1 {
                                    nid = pool.go(st, d) as i16;
                                }

                                let nv = if val != 0 { MODI - val } else { 0 };
                                dp.add_cell(epoch, p, j, nid as usize, nv);
                            }
                        }
                    }
                }

                for i in 0..group_t {
                    let right = n - (occ[i] + k);
                    let fac = powm[right];
                    for parity in 0..2 {
                        let row = parity * MAXT + i;
                        let ac = dp.active_cnt[row];
                        for z in 0..ac {
                            let st = dp.active[row * MAXST + z] as usize;
                            let corr = invpow[k - pool.classes[st] as usize];
                            let term = (dp.dp[row * MAXST + st] as i64 * fac % MOD * corr % MOD) as i32;
                            ans += term;
                            if ans >= MODI {
                                ans -= MODI;
                            }
                        }
                    }
                }

                l = r;
            }

            pool.shrink();
        }

        out.push(ans.to_string());
    }

    println!("{}", out.join("\n"));
}
