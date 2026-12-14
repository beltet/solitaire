#!/usr/bin/env python3
"""Original deterministic 1x pixel deck. Requires locally installed Pillow; no fonts/assets."""
from pathlib import Path
from PIL import Image, ImageDraw
import html

ROOT = Path(__file__).resolve().parent
OUT = ROOT / 'masters'
OUT.mkdir(exist_ok=True)
W,H=64,88
PAPER='#fcf8eb'; INK='#252330'; RED='#ae2334'; GOLD='#e4bf70'; SKIN='#eab28a'; HAIR='#50362e'; BLUE='#244768'; GREEN='#315e51'; CREAM='#f8eaca'
SUITS=['clubs','diamonds','hearts','spades']
MASKS={
'hearts':['.##.##.','#######','#######','.#####.','..###..','...#...','.......'],
'diamonds':['...#...','..###..','.#####.','#######','.#####.','..###..','...#...'],
'spades':['...#...','..###..','.#####.','#######','##.#.##','...#...','..###..'],
'clubs':['..###..','..###..','.#####.','#######','##.#.##','...#...','..###..']}
FONT={
'A':['01110','10001','10001','11111','10001','10001','10001'],
'2':['11110','00001','00001','01110','10000','10000','11111'],
'3':['11110','00001','00001','01110','00001','00001','11110'],
'4':['10010','10010','10010','11111','00010','00010','00010'],
'5':['11111','10000','10000','11110','00001','00001','11110'],
'6':['01111','10000','10000','11110','10001','10001','01110'],
'7':['11111','00001','00010','00100','01000','01000','01000'],
'8':['01110','10001','10001','01110','10001','10001','01110'],
'9':['01110','10001','10001','01111','00001','00001','11110'],
'J':['00111','00010','00010','00010','10010','10010','01100'],
'Q':['01110','10001','10001','10001','10101','10010','01101'],
'K':['10001','10010','10100','11000','10100','10010','10001'],
'10':['010111','110101','010101','010101','010101','010101','111111']}
RANKS=['A','2','3','4','5','6','7','8','9','10','J','Q','K']

def rect(d,xy,c): d.rectangle(xy,fill=c)
def polygon(d,points,c): d.polygon(points,fill=c)
def line(d,points,c,width=1): d.line(points,fill=c,width=width)
def stamp(im,mask,x,y,col,scale=1):
 d=ImageDraw.Draw(im)
 for yy,row in enumerate(mask):
  for xx,v in enumerate(row):
   if v in '#1': rect(d,(x+xx*scale,y+yy*scale,x+(xx+1)*scale-1,y+(yy+1)*scale-1),col)

def frame():
 im=Image.new('RGB',(W,H),PAPER); d=ImageDraw.Draw(im)
 d.rectangle((0,0,63,87),outline=INK); d.point([(0,0),(63,0),(0,87),(63,87)],fill=PAPER)
 return im

def index(im,suit,rank):
 layer=Image.new('RGB',(W,H),PAPER)
 color=RED if suit in ('hearts','diamonds') else INK
 stamp(layer,FONT[rank],4,4,color); stamp(layer,MASKS[suit],3,13,color)
 # Only copy the reserved corner; lower corner is an exact 180 degree copy.
 corner=layer.crop((3,3,11,20)); im.paste(corner,(3,3)); im.paste(corner.transpose(Image.Transpose.ROTATE_180),(53,68))

def jack(t, coat, accent, hair, skin):
 # Swept sleeve and left-facing profile, with diagonal polearm and feather.
 polygon(t,[(13,43),(14,36),(20,32),(27,30),(35,33),(43,36),(50,42),(50,43)],INK)
 polygon(t,[(14,42),(16,36),(23,33),(29,33),(34,37),(43,37),(49,42)],coat)
 polygon(t,[(14,39),(20,34),(25,34),(30,39),(29,43),(13,43)],accent)
 line(t,[(15,40),(20,37),(25,38),(27,42)],GOLD,2)
 polygon(t,[(27,24),(29,19),(36,19),(39,23),(38,30),(35,34),(28,33),(25,29)],hair)
 polygon(t,[(28,23),(35,21),(37,24),(36,29),(33,32),(28,32),(26,30),(26,28),(23,27),(26,25)],skin)
 rect(t,(27,24,28,24),INK); line(t,[(25,29),(29,29)],hair); line(t,[(31,30),(34,28)],'#b96e59')
 polygon(t,[(25,22),(27,18),(33,16),(39,19),(39,22),(32,21)],INK)
 polygon(t,[(26,21),(28,18),(33,17),(38,20),(38,21),(32,20)],accent)
 line(t,[(26,22),(38,22)],GOLD)
 polygon(t,[(34,18),(37,13),(42,11),(40,15),(37,19)],CREAM); line(t,[(34,18),(40,13)],GOLD)
 polygon(t,[(26,33),(29,31),(34,34),(32,38)],PAPER)
 line(t,[(19,43),(43,19)],INK,3); line(t,[(19,43),(43,19)],GOLD)
 polygon(t,[(41,19),(46,14),(48,15),(46,20),(42,22)],INK)
 polygon(t,[(42,19),(46,15),(47,15),(45,19),(43,20)],CREAM)
 line(t,[(39,21),(44,23)],GOLD)
 polygon(t,[(29,36),(31,34),(34,35),(35,38),(32,40),(29,39)],skin); line(t,[(31,37),(33,37)],hair)
 line(t,[(16,42),(22,39)],CREAM)

def queen(t, coat, accent, hair, skin):
 # Three-quarter head, long curling hair, flower and diagonal sash.
 polygon(t,[(13,43),(16,36),(21,32),(26,29),(39,29),(46,33),(50,39),(50,43)],INK)
 polygon(t,[(14,42),(17,36),(24,32),(35,32),(44,34),(49,39),(49,43)],accent)
 polygon(t,[(17,39),(22,34),(27,33),(33,36),(39,33),(45,36),(47,43),(15,43)],coat)
 polygon(t,[(37,21),(40,24),(40,32),(44,35),(43,39),(40,38),(38,35),(37,39),(34,37),(33,27)],hair)
 line(t,[(39,26),(38,33),(42,37)],GOLD)
 polygon(t,[(25,22),(28,19),(36,19),(39,22),(38,30),(35,33),(29,33),(25,30)],hair)
 polygon(t,[(27,22),(35,21),(37,23),(38,27),(40,28),(38,29),(37,31),(35,33),(30,33),(27,30)],skin)
 line(t,[(28,24),(30,24)],INK); rect(t,(34,24,35,24),INK); line(t,[(35,25),(35,28),(37,28)],'#b96e59')
 line(t,[(32,30),(35,30)],RED); rect(t,(29,27,30,27),'#d58a6c')
 polygon(t,[(25,22),(25,17),(28,19),(31,15),(34,19),(38,16),(39,22)],INK)
 polygon(t,[(26,21),(26,19),(29,21),(31,17),(34,21),(38,18),(38,21)],GOLD)
 rect(t,(30,20,32,21),RED); rect(t,(36,20,37,20),BLUE)
 polygon(t,[(26,33),(29,31),(32,35),(35,32),(38,33),(34,38),(31,36),(29,38)],CREAM)
 polygon(t,[(23,34),(26,32),(39,43),(34,43)],GOLD); line(t,[(24,34),(34,42)],PAPER)
 # Long flower stem, petals and a hand, all separate from face.
 line(t,[(19,27),(24,42)],GREEN,2); polygon(t,[(20,34),(15,31),(15,34),(21,37)],GREEN)
 polygon(t,[(21,37),(25,33),(26,34),(23,39)],GREEN)
 for x,y in [(16,24),(20,24),(18,22),(18,27)]: rect(t,(x,y,x+2,y+2),RED)
 rect(t,(18,25,20,26),GOLD)
 polygon(t,[(21,38),(23,37),(26,38),(27,40),(24,42),(22,41)],skin); line(t,[(23,39),(25,39)],hair)

def king(t, coat, accent, hair, skin):
 # Profile leans left; the opposite shoulder wears a mantle. Tall wide blade.
 polygon(t,[(13,43),(13,37),(17,32),(22,30),(35,31),(41,34),(49,37),(50,43)],INK)
 polygon(t,[(14,42),(14,37),(18,33),(24,31),(33,33),(39,36),(48,38),(49,43)],coat)
 polygon(t,[(14,37),(19,32),(24,32),(27,36),(23,43),(13,43)],accent)
 line(t,[(15,38),(19,34),(22,34),(25,37),(22,42)],GOLD,2)
 polygon(t,[(24,20),(28,18),(35,19),(38,23),(37,31),(34,35),(27,34),(23,30)],hair)
 polygon(t,[(25,22),(32,20),(36,22),(36,25),(38,27),(39,28),(36,29),(34,31),(28,32),(25,30)],skin)
 rect(t,(32,24,34,24),INK); line(t,[(36,25),(36,27),(38,28)],'#b96e59')
 polygon(t,[(25,29),(28,30),(30,29),(33,30),(35,29),(35,32),(32,35),(29,37),(25,34)],hair)
 line(t,[(29,31),(33,31)],INK); line(t,[(27,34),(30,35),(32,34)],GOLD)
 polygon(t,[(23,22),(23,16),(26,18),(28,14),(31,17),(34,14),(37,18),(40,16),(39,23)],INK)
 polygon(t,[(24,21),(24,18),(27,20),(28,16),(31,19),(34,16),(37,20),(39,18),(38,22)],GOLD)
 rect(t,(26,20,27,21),RED); rect(t,(31,19,32,21),BLUE); rect(t,(36,20,37,21),RED)
 polygon(t,[(24,34),(27,32),(31,37),(34,33),(36,35),(31,40)],PAPER)
 # Sword has broad filled blade and cross-guard, not a thin staff.
 polygon(t,[(43,13),(47,19),(47,32),(41,32),(41,19)],INK)
 polygon(t,[(44,15),(46,20),(46,31),(42,31),(42,20)],CREAM)
 line(t,[(44,18),(44,30)],'#a4adb1'); rect(t,(39,32,49,34),INK); rect(t,(40,32,48,33),GOLD)
 rect(t,(43,34,45,40),hair); rect(t,(42,40,46,41),GOLD)
 polygon(t,[(36,37),(39,35),(43,36),(44,39),(40,41),(37,40)],skin); line(t,[(39,37),(42,37)],hair)
 for x,y in ((16,39),(19,37),(21,40)): rect(t,(x,y,x+1,y+1),CREAM)

def court(im,suit,rank):
 d=ImageDraw.Draw(im)
 # Expanded field remains clear of the two corner index zones.
 rect(d,(11,10,52,77),INK); rect(d,(12,11,51,76),GOLD); rect(d,(13,12,50,75),CREAM)
 top=Image.new('RGBA',(W,H),(0,0,0,0)); t=ImageDraw.Draw(top)
 palette={'hearts':(RED,BLUE),'diamonds':('#af5439','#315e51'),'clubs':(GREEN,RED),'spades':(BLUE,'#a54d3b')}
 coat,accent=palette[suit]
 hair={'hearts':'#50362e','diamonds':'#7a4930','clubs':'#282733','spades':'#55454b'}[suit]
 skin={'hearts':'#eab28a','diamonds':'#d99a74','clubs':'#e1b991','spades':'#ca8e6d'}[suit]
 {'J':jack,'Q':queen,'K':king}[rank](t,coat,accent,hair,skin)
 # Opposing-facing suit families change pose/prop placement, not only palette.
 if suit in ('diamonds','spades'): top=top.transpose(Image.Transpose.FLIP_LEFT_RIGHT)
 im.paste(top,(0,0),top); bottom=top.transpose(Image.Transpose.ROTATE_180); im.paste(bottom,(0,0),bottom)
 # A small seam jewel rather than a full-width horizontal band.
 d=ImageDraw.Draw(im); polygon(d,[(31,41),(34,43),(32,46),(29,44)],INK); polygon(d,[(31,42),(33,43),(32,45),(30,44)],GOLD)
 index(im,suit,rank)
 return im

def pairs(y): return [(20,y),(44,y)]
LAYOUT={2:[(32,25),(32,63)],3:[(32,23),(32,44),(32,65)],4:pairs(28)+pairs(60),5:pairs(28)+[(32,44)]+pairs(60),6:pairs(24)+pairs(44)+pairs(64),7:pairs(24)+[(32,34)]+pairs(44)+pairs(64),8:sum((pairs(y) for y in (23,37,51,65)),[]),9:sum((pairs(y) for y in (23,37,51,65)),[])+[(32,44)],10:sum((pairs(y) for y in (20,32,44,56,68)),[])}
def face(suit,rank):
 im=frame()
 if rank in 'JQK' and rank!='10': return court(im,suit,rank)
 col=RED if suit in ('hearts','diamonds') else INK
 if rank=='A': stamp(im,MASKS[suit],25,36,col,2)
 else:
  for x,y in LAYOUT[int(rank)]: stamp(im,MASKS[suit],x-3,y-3,col)
 index(im,suit,rank); return im

def back(n):
 im=frame(); d=ImageDraw.Draw(im)
 bg=['#172944','#173f54','#173d38','#204a3b'][n]; light=['#7193a5','#eee1bd','#e4bf70','#a7bb85'][n]
 rect(d,(4,4,59,83),bg); d.rectangle((4,4,59,83),outline=GOLD); d.rectangle((7,7,56,80),outline=light)
 if n==0:
  d.ellipse((18,23,45,64),outline=light); d.ellipse((23,30,40,57),outline=GOLD)
  line(d,[(32,13),(32,75)],light); line(d,[(11,44),(53,44)],light)
  d.ellipse((28,40,35,47),fill=GOLD); rect(d,(18,28,20,30),'#ae593f'); rect(d,(43,57,45,59),'#ae593f')
  for x,y in ((12,13),(50,13),(12,73),(50,73),(17,53),(45,32)): rect(d,(x,y,x+1,y+1),GOLD)
 elif n==1:
  for y in range(12,72,8):
   for x in range(10,53,8):
    line(d,[(x,y),(x+3,y+3),(x+6,y)],light,2); line(d,[(x,y+4),(x+3,y+7),(x+6,y+4)],'#527b89')
  rect(d,(24,35,39,52),bg); d.rectangle((24,35,39,52),outline=GOLD)
  line(d,[(26,38),(37,49),(37,38),(26,49),(26,38)],light,2)
 elif n==2:
  for x in (14,25,38,49):
   line(d,[(x,12),(x,27),(32,39),(32,49),(x,61),(x,75)],'#588a78')
   for y in (13,26,62,74): rect(d,(x-1,y-1,x+1,y+1),GOLD)
  d.ellipse((24,36,39,51),outline=GOLD); rect(d,(30,39,33,48),GOLD); rect(d,(27,42,36,45),GOLD)
  for x,y in ((18,34),(46,34),(18,53),(46,53)): rect(d,(x,y,x+2,y+2),'#d77944')
 else:
  for y in (10,25,40,55,70): line(d,[(9,y),(54,y)],'#789878')
  for x in (10,24,39,53): line(d,[(x,9),(x,78)],'#789878')
  for x in (16,31,46):
   line(d,[(x,75),(x,14)],'#96af7f')
   for y in (18,33,48,63):
    polygon(d,[(x,y+6),(x-5,y+2),(x-5,y),(x-2,y+1),(x,y+4)],'#b3c987')
    polygon(d,[(x,y+9),(x+5,y+5),(x+5,y+3),(x+2,y+4),(x,y+7)],'#679b6e')
   rect(d,(x+5,12,x+6,13),GOLD)
 return im

def svg(im,path,title):
 # Identical opaque raster expressed as integer SVG rectangles; no external resources.
 pixels=im.load(); lines=[f'<svg xmlns="http://www.w3.org/2000/svg" width="64" height="88" viewBox="0 0 64 88" shape-rendering="crispEdges"><title>{html.escape(title)}</title>']
 for y in range(H):
  x=0
  while x<W:
   c=pixels[x,y]; end=x+1
   while end<W and pixels[end,y]==c: end+=1
   lines.append(f'<rect x="{x}" y="{y}" width="{end-x}" height="1" fill="#{c[0]:02x}{c[1]:02x}{c[2]:02x}"/>'); x=end
 lines.append('</svg>'); path.write_text('\n'.join(lines)+'\n',encoding='utf8')

def main():
 cards=[]; rows=['column\trow\tfile\ttype\tsuit\trank']
 for si,suit in enumerate(SUITS):
  for ri,rank in enumerate(RANKS):
   im=face(suit,rank); name=f'{suit}-{rank.lower()}'; im.save(OUT/(name+'.png')); cards.append(im)
   rows.append(f'{ri}\t{si}\tmasters/{name}.png\tface\t{suit}\t{rank}')
   if rank in ('J','Q','K'): svg(im,OUT/(name+'.svg'),name)
 names=['midnight-orrery','tide-loom','firefly-switchboard','glasshouse-after-rain']
 for i,name in enumerate(names):
  im=back(i); im.save(OUT/(name+'.png')); svg(im,OUT/(name+'.svg'),name); cards.append(im); rows.append(f'{i}\t4\tmasters/{name}.png\tback\t-\t-')
 atlas=Image.new('RGB',(13*W,5*H),'#48675d')
 for i,im in enumerate(cards): atlas.paste(im,((i%13)*W,(i//13)*H))
 atlas.save(ROOT/'atlas-1x.png'); atlas.resize((atlas.width*3,atlas.height*3),Image.Resampling.NEAREST).save(ROOT/'atlas-3x-nearest.png')
 # Blind court proof: erase both index rectangles, leaving the art untouched.
 courts=Image.new('RGB',(3*W,4*H),'#48675d')
 for si,suit in enumerate(SUITS):
  for ri,rank in enumerate(('J','Q','K')):
   card=face(suit,rank); d=ImageDraw.Draw(card)
   rect(d,(3,3,10,19),PAPER); rect(d,(53,68,60,84),PAPER)
   courts.paste(card,(ri*W,si*H))
 courts.save(ROOT/'courts-no-indices-1x.png')
 courts.resize((courts.width*3,courts.height*3),Image.Resampling.NEAREST).save(ROOT/'courts-no-indices-3x.png')
 # Separate master mask sprites, transparent background; images are 7x7 native.
 for suit in SUITS:
  col=RED if suit in ('hearts','diamonds') else INK
  im=Image.new('RGBA',(7,7),(0,0,0,0)); stamp(im,MASKS[suit],0,0,col); im.save(OUT/(suit+'-pip.png'))
  paths=[f'<svg xmlns="http://www.w3.org/2000/svg" width="7" height="7" viewBox="0 0 7 7" shape-rendering="crispEdges"><title>{suit} pip</title>']
  for y,row in enumerate(MASKS[suit]):
   for x,c in enumerate(row):
    if c=='#': paths.append(f'<rect x="{x}" y="{y}" width="1" height="1" fill="{col}"/>')
  paths.append('</svg>'); (OUT/(suit+'-pip.svg')).write_text('\n'.join(paths)+'\n',encoding='utf8')
  for rank in RANKS:
   idx=Image.new('RGBA',(8,17),(0,0,0,0)); stamp(idx,FONT[rank],1,1,col); stamp(idx,MASKS[suit],0,10,col); idx.save(OUT/(f'{suit}-{rank.lower()}-index.png'))
 (ROOT/'atlas-manifest.tsv').write_text('\n'.join(rows)+'\n',encoding='utf8')
 print('Generated 52 faces, 12 court SVGs, 4 back PNG/SVGs, 4 masks and 13x5 atlas.')
if __name__=='__main__': main()
