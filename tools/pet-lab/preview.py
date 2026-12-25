import sys
from PIL import Image
import subprocess
def L(n):
    f=open(n+'.pam','rb').read();i=f.index(b'ENDHDR\n')+7;h=f[:i].split();w=int(h[2]);H=int(h[4]);return Image.frombytes('RGBA',(w,H),f[i:])
def C(ls):
    im=Image.new('RGBA',L(ls[0]).size,(205,232,222,255))
    for l in ls: im.alpha_composite(L(l))
    return im
a=C(['tail','body','head']);b=C(['tail','body','scarf','blink','cap'])
o=Image.new('RGB',(a.width*2,a.height));o.paste(a.convert('RGB'),(0,0));o.paste(b.convert('RGB'),(a.width,0));o.save('out.png')
