import sys
def min_change(s):
    n = len(s)
    cnt1 = s.count('1')
    if cnt1 == 0:
        return -1
    if n == 1:
        return 0
    diff = cnt1  * 2 - n
    pre_pos = False
    pre_non = False
    pre = 0
    for ch in s:
        pre += 1 if ch == '1' else -1
        if pre > 0: pre_pos = True
        if pre >= 0: pre_non = True
    
    suff = 0
    suff_pos = False
    suff_non = False
    for ch in reversed(s):
        suff += 1 if ch == '1' else -1
        if suff > 0: suff_pos = True
        if suff >= 0: suff_non = True
    
    
    if diff >= 0:
        k = 1
    elif diff == -1 or pre_pos or suff_pos:
        k = 2
    elif pre_non or suff_non or ("11" in s):
        k = 3
    else:
        k = 4
    return n - 1 + k

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    it = iter(data)
    t = int(next(it))
    for i in range(t):
        n = int(next(it))
        s = next(it)
        print(min_change(s))
        
if __name__ == "__main__":
    main()  
        
        
    
        