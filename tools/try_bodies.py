"""try variants: var.py src func <<< bodies separated by lines of ===="""
import sys,re,subprocess,os
src,func=sys.argv[1:3]
orig=open(src).read()
m=re.search(r'^[^\n;{}]*\b'+func+r'\([^;{]*\)\s*\{\n.*?^\}\n',orig,re.S|re.M)
mode='-v' in sys.argv
try:
    for i,b in enumerate(sys.stdin.read().split('====\n')):
        open(src,'w').write(orig[:m.start()]+b.strip('\n')+'\n'+orig[m.end():])
        r=subprocess.run(['.venv/bin/python','tools/match.py',src,func],capture_output=True,text=True)
        o=r.stdout+r.stderr
        l=[x for x in o.splitlines() if re.match('(OK|DIFF)|.*(error|parse)',x)]
        print(i,l[0] if l else o[-300:])
        if mode: print('\n'.join(x[:100] for x in o.splitlines() if '|' in x[:8]))
finally:
    open(src,'w').write(orig)
