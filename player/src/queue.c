/* halimj, 2026. GPL-3.0-or-later with the additional permission described in NOTICES.md (linking with the Helix MP3 decoder). Playback queue: source list + position + modes.
 * Shuffle uses a seeded bijection of [0, n) (no per-song memory): the chosen
 * song plays first, every other song once, then the pass ends. */
#include "queue.h"
#include <string.h>
unsigned queue_mode;
int (*queue_resolve)(const struct QueueSource *,uint32_t,char *);
static struct QueueSource source;
static uint32_t base,count;           /* current base index, list length */
static uint32_t pass_start,pass_q,seed;
/* Play Next / Add to Queue (17.0): the paths live in QUEUE_OVERLAY slots;
 * up[0..overlay_n) are the slots of the songs still to come, in order. A
 * slot of a song that has played stays taken while the history holds it
 * (Left goes back to it); a new song takes a free slot, else the oldest
 * such history entry gives its slot up. */
static char overlay[QUEUE_OVERLAY][STORAGE_PATH],current_overlay[STORAGE_PATH];
static uint8_t up[QUEUE_OVERLAY],cur_slot;
static unsigned overlay_n,on_overlay,stay,pn_changed;
/* 17.0 play history: the songs that played, oldest first; hist[hpos] is the
 * current one (Left goes back, Right forward again). A list song is its place
 * (base, shuffle step); a Play Next / queued song also its slot (SLOT_LIST:
 * none; SLOT_GONE: its path is no longer held). Cleared when a list starts. */
#define HIST 17
#define SLOT_LIST 0xffu
#define SLOT_GONE 0xfeu
static struct {uint32_t base,q;uint8_t slot;} hist[HIST];
static unsigned hlen,hpos;

static uint32_t mix(uint32_t x){x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;x^=x>>16;return x;}
/* Bijection on [0, n) by cycle-walking a keyed permutation of the next power of two. */
static uint32_t permute(uint32_t x,uint32_t n,uint32_t key){
 if(n<2)return 0;
 unsigned bits=1;while((1u<<bits)<n)bits++;uint32_t mask=(1u<<bits)-1,a=(mix(key)|1u)&mask,b=mix(key+1)&mask,c=(mix(key+2)|1u)&mask;
 do{x=(x*a+b)&mask;x^=x>>(bits/2+1);x=(x*c)&mask;x^=x>>(bits/3+1);}while(x>=n);
 return x;
}
static uint32_t shuffle_at(uint32_t q){
 if(!q)return pass_start;
 uint32_t t=permute(q-1,count-1,seed);return t<pass_start?t:t+1;
}
static void new_pass(uint32_t start){pass_start=start;pass_q=0;seed=mix(seed+0x9e3779b9u+start);}
static void hist_reset(void){hlen=1;hpos=0;hist[0].base=base;hist[0].q=pass_q;hist[0].slot=on_overlay?SLOT_GONE:SLOT_LIST;}
/* The songs to come into slots 0..overlay_n-1, in order (the slots are
 * swapped byte by byte: no buffer); every other slot is free. */
static void compact(void){
 for(unsigned i=0;i<overlay_n;i++){
  unsigned s=up[i];if(s==i)continue;
  for(unsigned k=0;k<STORAGE_PATH;k++){char t=overlay[i][k];overlay[i][k]=overlay[s][k];overlay[s][k]=t;}
  for(unsigned j=i+1;j<overlay_n;j++)if(up[j]==i)up[j]=(uint8_t)s;
  up[i]=(uint8_t)i;
 }
 for(unsigned i=overlay_n;i<QUEUE_OVERLAY;i++)up[i]=(uint8_t)i;
}
void queue_set(const struct QueueSource *src,uint32_t index){
 memcpy(&source,src,sizeof(source));count=src->kind==QUEUE_SINGLE?1:src->count;
 compact();   /* (main.c keeps the songs to come across a new list: queue_overlay_import) */
 base=index<count?index:0;if(overlay_n||on_overlay)pn_changed=1;overlay_n=0;on_overlay=0;stay=0;
 new_pass(base);hist_reset();
}
const struct QueueSource *queue_source(void){return &source;}
uint32_t queue_count(void){return source.kind==QUEUE_NONE?0:count;}
uint32_t queue_index(void){return base;}
int queue_on_overlay(void){return on_overlay;}
int queue_path(uint32_t i,char *out){
 if(source.kind==QUEUE_NONE||i>=count)return -1;
 if(source.kind==QUEUE_SINGLE){memcpy(out,source.text,STORAGE_PATH);return 0;}
 return queue_resolve?queue_resolve(&source,i,out):-1;
}
int queue_current(char *out){
 if(on_overlay){memcpy(out,current_overlay,STORAGE_PATH);return 0;}
 return queue_path(base,out);
}
static int take_overlay(char *out){
 if(!overlay_n)return 0;
 cur_slot=up[0];memcpy(current_overlay,overlay[cur_slot],STORAGE_PATH);
 memmove(up,up+1,overlay_n-1);overlay_n--;on_overlay=1;pn_changed=1;
 memcpy(out,current_overlay,STORAGE_PATH);return 1;
}
/* 1: moved to i; -1: moved to i but it cannot be played (missing playlist file) */
static int go(uint32_t i,char *out){base=i;if(on_overlay)pn_changed=1;on_overlay=0;return queue_path(base,out)?-1:1;}
static int next_once(int manual,char *out){
 if(queue_mode==MODE_REPEAT_ONE&&!manual)return queue_current(out)?0:1;
 if(take_overlay(out))return 1;
 if(stay){stay=0;if(base<count&&queue_mode!=MODE_SHUFFLE)return go(base,out);}
 if(queue_mode==MODE_SHUFFLE){
  if(on_overlay){on_overlay=0;}
  if(pass_q+1<count){pass_q++;return go(shuffle_at(pass_q),out);}
  if(!manual)return 0;
  new_pass(mix(seed)%count);return go(pass_start,out);
 }
 if(base+1<count)return go(base+1,out);
 if(queue_mode==MODE_NORMAL&&!manual)return 0;
 return go(0,out);
}
/* Unplayable entries are skipped; at most one full lap, so a list with nothing
 * playable ends instead of spinning. */
/* History entry e becomes the current song: 1 with its path, 0 when it cannot be played back. */
static int restore(unsigned e,char *out){
 if(hist[e].slot==SLOT_GONE)return 0;
 base=hist[e].base;pass_q=hist[e].q;stay=0;
 if(hist[e].slot==SLOT_LIST){if(on_overlay)pn_changed=1;on_overlay=0;return queue_path(base,out)?0:1;}
 cur_slot=hist[e].slot;memcpy(current_overlay,overlay[cur_slot],STORAGE_PATH);on_overlay=1;pn_changed=1;
 memcpy(out,current_overlay,STORAGE_PATH);return 1;
}
static void drop_oldest(void){memmove(hist,hist+1,(hlen-1)*sizeof(hist[0]));hlen--;hpos--;}
/* The song that just became current goes after hist[hpos] (what came after it is forgotten). */
static void record(void){
 hlen=hpos+1;
 if(hlen==HIST)drop_oldest();
 hist[hlen].base=base;hist[hlen].q=pass_q;hist[hlen].slot=on_overlay?cur_slot:SLOT_LIST;
 hpos=hlen++;
}
int queue_next(int manual,char *out){
 if(source.kind==QUEUE_NONE||!count)return 0;
 if(!(queue_mode==MODE_REPEAT_ONE&&!manual))
  /* 17.0: back in the history (Left), Right and a song's end go forward through it */
  while(hpos+1<hlen){hpos++;if(restore(hpos,out))return 1;}
 uint32_t keep_base=base,keep_q=pass_q;int keep_ov=on_overlay;
 for(uint32_t tries=0;tries<=count;tries++){
  int r=next_once(manual,out);
  if(r>0){if(!(queue_mode==MODE_REPEAT_ONE&&!manual))record();return r;}
  if(!r)break;}
 base=keep_base;pass_q=keep_q;on_overlay=keep_ov;   /* nothing playable: stay put */
 return 0;
}
static int prev_once(char *out){
 if(on_overlay)return go(base,out);
 stay=0;
 if(queue_mode==MODE_SHUFFLE){if(!pass_q)return 0;pass_q--;return go(shuffle_at(pass_q),out);}
 if(base)return go(base-1,out);
 /* 11.0: Normal wraps like Repeat All (Left on the first song: the last). */
 if(queue_mode==MODE_REPEAT_ALL||queue_mode==MODE_NORMAL)return go(count-1,out);
 return 0;
}
int queue_prev(char *out){
 if(source.kind==QUEUE_NONE||!count)return 0;
 /* 17.0: the song that played before this one (Play Next, queued and shuffled songs too) */
 for(unsigned e=hpos;e-->0;)if(restore(e,out)){hpos=e;return 1;}
 /* none: the list's previous song, as before 17.0; it goes first in the history */
 uint32_t keep_base=base,keep_q=pass_q;int keep_ov=on_overlay;
 for(uint32_t tries=0;tries<=count;tries++){
  int r=prev_once(out);
  if(r>0){
   if(queue_mode!=MODE_SHUFFLE&&base>=keep_base&&!keep_ov){hist_reset();return r;}   /* wrapped from the first song to the last: the list goes on from there, as before 17.0 */
   if(hlen==HIST)hlen--;
   memmove(hist+1,hist,hlen*sizeof(hist[0]));hlen++;hpos=0;
   hist[0].base=base;hist[0].q=pass_q;hist[0].slot=SLOT_LIST;
   return r;}
  if(!r)break;}
 base=keep_base;pass_q=keep_q;on_overlay=keep_ov;
 return 0;
}
int queue_restart(char *out){
 if(source.kind==QUEUE_NONE||!count)return 0;
 if(overlay_n)pn_changed=1;
 overlay_n=0;
 int r=queue_mode==MODE_SHUFFLE?(new_pass(mix(seed^0x5bd1e995u)%count),go(pass_start,out)):go(0,out);
 hist_reset();
 return r<0?queue_next(0,out):r;
}
/* A free slot: not a song to come nor one the history holds (the current
 * song's included); else the oldest history entries are forgotten. */
static int free_slot(void){
 for(;;){
  for(unsigned s=0;s<QUEUE_OVERLAY;s++){
   unsigned used=0;
   for(unsigned i=0;i<overlay_n&&!used;i++)used=up[i]==s;
   for(unsigned e=0;e<hlen&&!used;e++)used=hist[e].slot==s;
   if(on_overlay&&cur_slot==s)used=1;
   if(!used)return (int)s;
  }
  if(!hpos)return -1;
  drop_oldest();
 }
}
static int put(const char *path,unsigned last){
 unsigned n=strlen(path);if(n>=STORAGE_PATH||overlay_n==QUEUE_OVERLAY)return -1;
 int s=free_slot();if(s<0)return -1;
 memcpy(overlay[s],path,n+1);
 if(last)up[overlay_n]=(uint8_t)s;else{memmove(up+1,up,overlay_n);up[0]=(uint8_t)s;}
 overlay_n++;pn_changed=1;return 0;
}
int queue_play_next(const char *path){return put(path,0);}
int queue_add_queue(const char *path){return put(path,1);}   /* 17.0 Add to Queue: after every song to come */
/* 22.0: its slot is free again once no song to come nor the history holds it (free_slot). */
int queue_remove_waiting(unsigned w,const char *path){
 unsigned j=w;
 if(j>=overlay_n||strcmp(overlay[up[j]],path))for(j=0;j<overlay_n&&strcmp(overlay[up[j]],path);j++);
 if(j>=overlay_n)return -1;
 memmove(up+j,up+j+1,overlay_n-j-1);overlay_n--;pn_changed=1;return 0;
}
void queue_clear_waiting(void){if(overlay_n)pn_changed=1;overlay_n=0;}
int queue_move_waiting(unsigned w,int d){
 unsigned o=w+(unsigned)d;if(w>=overlay_n||o>=overlay_n)return -1;
 uint8_t t=up[w];up[w]=up[o];up[o]=t;pn_changed=1;return 0;
}
void queue_set_mode(unsigned mode){
 if(mode>=MODE_COUNT)mode=MODE_NORMAL;
 if(mode==MODE_SHUFFLE&&queue_mode!=MODE_SHUFFLE)new_pass(base);
 queue_mode=mode;
}
void queue_playlist_removed(uint32_t id,uint32_t i){
 if(source.kind!=QUEUE_PLAYLIST||source.playlist!=id||!count)return;
 hist_reset();   /* (places in the playlist moved) */
 count--;source.count=count;
 if(i<base)base--;
 else if(i==base&&!on_overlay){
  /* The playing song continues; progression resumes at the entry that
   * moved into its place. */
  stay=1;if(base>=count&&count)base=count-1,stay=0;
 }
 if(pass_start>=count)pass_start=count?count-1:0;
}
void queue_playlist_moved(uint32_t id,uint32_t from,uint32_t to){
 if(source.kind!=QUEUE_PLAYLIST||source.playlist!=id)return;
 hist_reset();
 /* 11.0: entries `from` and `to` were exchanged (neighbours as shown; a
  * playlist may hide a missing entry between them, which stays in place). */
 if(base==from)base=to;else if(base==to)base=from;
}
unsigned queue_pn_changed(void){return pn_changed;}
void queue_pn_saved(void){pn_changed=0;}
unsigned queue_overlay_count(void){return overlay_n;}
char *queue_overlay_entry(unsigned i){return overlay[i<overlay_n?up[i]:i<QUEUE_OVERLAY?i:0];}   /* (beyond the songs to come: slot i, the loader's scratch) */
char *queue_overlay_current(void){return current_overlay;}
void queue_overlay_import(unsigned n,unsigned on){
 overlay_n=n<=QUEUE_OVERLAY?n:0;for(unsigned i=0;i<QUEUE_OVERLAY;i++)up[i]=(uint8_t)i;   /* (queue_set() put them into slots 0..n-1) */
 on_overlay=on!=0;pn_changed=0;hist_reset();
}
void queue_pn_touch(void){pn_changed=1;}
/* 17.0 Queue screen. Items: the history's songs (played, the current one,
 * those Right goes forward through again; a played Play Next song whose path
 * is no longer held is left out), then the Play Next / queued songs to come. */
static unsigned hist_shown(unsigned e){return e==hpos||hist[e].slot!=SLOT_GONE;}
unsigned queue_items(unsigned *current){
 unsigned n=0;
 for(unsigned e=0;e<hlen;e++)if(hist_shown(e)){if(e==hpos&&current)*current=n;n++;}
 return n+overlay_n;
}
int queue_item(unsigned i,char *out,unsigned *kind){
 for(unsigned e=0;e<hlen;e++){
  if(!hist_shown(e))continue;
  if(i--)continue;
  *kind=e<hpos?QITEM_PLAYED:e==hpos?QITEM_CURRENT:QITEM_TO_COME;
  if(e==hpos)return queue_current(out);
  if(hist[e].slot==SLOT_LIST)return queue_path(hist[e].base,out);
  memcpy(out,overlay[hist[e].slot],STORAGE_PATH);return 0;
 }
 if(i>=overlay_n)return -1;
 *kind=QITEM_WAITING;memcpy(out,overlay[up[i]],STORAGE_PATH);return 0;
}
/* The list's place after everything the history and the songs to come hold
 * (count: none; Shuffle has no fixed next songs). */
uint32_t queue_list_next(void){
 if(source.kind==QUEUE_NONE||source.kind==QUEUE_SINGLE||queue_mode==MODE_SHUFFLE)return count;
 uint32_t b=base;
 for(unsigned e=hpos;e<hlen;e++)if(hist[e].slot==SLOT_LIST)b=hist[e].base;
 return b+1;
}
/* Item i becomes the current song: a song of the history is gone back or
 * forward to (as Left / Right); a song to come plays now, those before it are
 * dropped. 1 with its path. */
int queue_item_jump(unsigned i,char *out){
 for(unsigned e=0;e<hlen;e++){
  if(!hist_shown(e))continue;
  if(i--)continue;
  if(!restore(e,out))return 0;
  hpos=e;return 1;
 }
 if(i>=overlay_n)return 0;
 memmove(up,up+i,overlay_n-i);overlay_n-=i;
 hlen=hpos+1;stay=0;
 if(!take_overlay(out))return 0;
 record();return 1;
}
/* List song `index` plays now (the songs to come stay to come, after it). */
int queue_list_jump(uint32_t index,char *out){
 if(source.kind==QUEUE_NONE||index>=count)return 0;
 hlen=hpos+1;stay=0;
 if(go(index,out)<0)return 0;
 record();return 1;
}
