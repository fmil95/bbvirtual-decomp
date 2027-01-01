"""alt.py src func old new...: try replacing `old` in the file by each `new`"""
import sys,subprocess,re
src,func,old,*new=sys.argv[1:]
o=open(src).read(); assert o.count(old)==1,o.count(old)
try:
    for n in new:
        open(src,'w').write(o.replace(old,n))
        r=subprocess.run(['.venv/bin/python','tools/match.py',src,func],capture_output=True,text=True)
        l=[x for x in (r.stdout+r.stderr).splitlines() if re.match('(OK|DIFF)|.*(error|parse)',x)]
        print(l[0][:90] if l else r.stderr[-300:],'<=',n.replace('\n',' ')[:100])
        if l and l[0].startswith('OK'): o=o.replace(old,n); break
finally: open(src,'w').write(o)
