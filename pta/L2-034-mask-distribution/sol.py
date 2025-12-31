import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    day = int(data[pos]); pos += 1
    p = int(data[pos]); pos += 1

    card = {}   # 身份证号 -> 最早可再次申请的日期
    law = {}    # 身份证号 -> 姓名（仅登记有症状者）
    mm = []     # 有症状者的身份证号，按出现顺序
    out = []

    for t in range(1, day + 1):
        rep = int(data[pos]); pos += 1
        peo = int(data[pos]); pos += 1
        recs = []
        for j in range(1, rep + 1):
            name = data[pos]
            cid = data[pos + 1]
            heal = int(data[pos + 2])
            tm = data[pos + 3]
            pos += 4
            if len(cid) != 18 or not cid.isdigit():
                continue
            if heal and cid not in law:
                law[cid] = name
                mm.append(cid)
            recs.append((tm, j, name, cid))

        recs.sort()
        for tm, j, name, cid in recs:
            if peo == 0:
                break
            if card.get(cid, 0) <= t:
                out.append(name.decode() + " " + cid.decode())
                card[cid] = t + p + 1
                peo -= 1

    for cid in mm:
        out.append(law[cid].decode() + " " + cid.decode())
    if out:
        sys.stdout.write("\n".join(out) + "\n")


main()
