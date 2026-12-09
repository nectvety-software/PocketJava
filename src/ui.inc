/* RetroMRE-inspired paper/orange launcher, drawn into the existing framebuffer. */
#define UI_PAPER 0xf7f2e7u
#define UI_ORANGE 0xc85a1eu
#define UI_INK 0x292820u
#define UI_LINE 0xd8c7adu
#define UI_SELECT 0xf7cba9u
static int ui_tab,ui_options,ui_choice;
static int ui_accept(int index){return index==0?ui_tab!=2:ui_tab==0||(ui_tab==1&&extension(paths[index-1],".jar"))||(ui_tab==2&&extension(paths[index-1],".jad"));}
static void ui_move(int direction){for(int i=0;i<=count;i++){selected=(selected+count+1+direction)%(count+1);if(ui_accept(selected))break;}}
static void ui_header(const char*title){drawrect(0,0,240,320,UI_PAPER);drawrect(0,0,240,39,UI_ORANGE);drawrect(6,23,4,4,0xffffff);drawrect(11,26,4,4,0xffffff);drawtext(22,20,title,0xffffff);}
#define UI_ROW_H 44
#define UI_LIST_TOP 66
#define UI_LIST_BOTTOM 286
static int ui_top;
static void ui_footer(const char*left,const char*right){drawrect(0,300,240,1,UI_LINE);drawtext(4,304,left,UI_INK);drawtext(198,304,right,UI_INK);}
static void ui_size(char*out,size_t cap,unsigned bytes){
    if(bytes>=1048576u)snprintf(out,cap,"%u.%uM",bytes/104857u,(bytes/104857u)%10u);
    else snprintf(out,cap,"%uK",(bytes+1023u)/1024u);
}
static void ui_arrows(int cx,int y,int up){for(int i=0;i<4;i++)drawrect(cx-i,y+(up?i:3-i),i*2+1,1,UI_INK);}
/* RetroMRE 6 px scroll track: raised thumb plus end arrows. */
static void ui_scrollbar(int y0,int y1,int total,int first,int rows){
    if(total<=rows)return;
    int track=y1-y0,bar=234,thumb=track*rows/total,max=total-rows,ty;
    if(thumb<12)thumb=12;if(max<1)max=1;ty=y0+(track-thumb)*first/max;
    drawrect(bar,y0,6,track,0xece2cd);drawrect(bar,y0,1,track,UI_LINE);
    drawrect(bar+1,ty,4,thumb,0xb0a898);drawrect(bar+1,ty+thumb-1,4,1,0x857d6f);drawrect(bar+4,ty,1,thumb,0x857d6f);
    if(first>0)ui_arrows(bar+2,y0+2,1);
    if(first+rows<total)ui_arrows(bar+2,y1-5,0);
}
/* One RetroMRE-style row: icon, file name, "JAR . size" subtitle. */
static void ui_row(int y,int index,int selected){
    char name[40],sub[40],size[12];
    if(selected)drawrect(0,y,240,UI_ROW_H-1,UI_SELECT);
    drawrect(0,y+UI_ROW_H-1,237,1,UI_LINE);
    drawrect(5,y+6,32,32,UI_LINE);drawrect(6,y+7,30,30,UI_PAPER);
    drawrect(12,y+17,16,10,index?UI_ORANGE:0x407aaa);drawrect(15,y+13,10,4,index?UI_ORANGE:0x407aaa);
    drawrect(15,y+22,3,3,UI_PAPER);drawrect(22,y+22,3,3,UI_PAPER);
    preview(name,index?basename_of(paths[index-1]):"BUILT-IN DEMO",20);
    drawtext(44,y+6,name,UI_INK);
    if(index){ui_size(size,sizeof(size),sizes[index-1]);snprintf(sub,sizeof(sub),"%s \xc2\xb7 %s",extension(paths[index-1],".jad")?"JAD":"JAR",size);}
    else snprintf(sub,sizeof(sub),"JAVA \xc2\xb7 BUILT-IN");
    drawtext(44,y+24,sub,0x686050);
}
static void ui_dialog(void){
    static const char*items[5];
    char keep_text[24];
    snprintf(keep_text,sizeof(keep_text),"5 KEEP SCREEN %s",vxpe_power_get_keep_on()?"ON":"OFF");
    items[0]="1 OPEN";items[1]="2 RESCAN";items[2]="3 INFO";items[3]="4 BACK";items[4]=keep_text;
    drawrect(14,84,212,144,UI_PAPER);drawrect(14,84,212,19,UI_INK);drawtext(22,86,"OPTIONS",0xffffff);
    for(int i=0;i<5;i++){int y=104+i*25;if(i==ui_choice)drawrect(15,y,210,24,UI_SELECT);drawtext(22,y+4,items[i],UI_INK);drawrect(15,y+24,210,1,UI_LINE);}
    ui_footer("OK","BACK");
}
static void ui_status(const char*text){
    /* Error text can exceed the 30-glyph row: wrap it over up to three lines. */
    char part[120];const char*rest=preview(part,text,31);
    if(!*rest){drawtext(4,288,part,UI_ORANGE);return;}
    drawrect(0,242,240,50,UI_PAPER);drawtext(4,244,part,UI_ORANGE);
    for(int row=1;row<3&&*rest;row++){rest=preview(part,rest,31);drawtext(4,244+row*13,part,UI_ORANGE);}
}
static void menu(void){
    char line[120];int total=0,position=0;
    if(ui_options){drawrect(0,0,240,300,0x8e8c7d);drawrect(0,300,240,20,UI_PAPER);ui_dialog();vm_graphic_flush_layer(&layer,1);return;}
    ui_header("POCKETJAVA");
    for(int i=0;i<=count;i++)if(ui_accept(i)){if(i==selected)position=total;total++;}
    snprintf(line,sizeof(line),"%d/%d",total?position+1:0,total);drawtext(206,20,line,0xffffff);
    static const char*tabs[]={"GAMES","JAR","JAD","INFO"};
    for(int t=0;t<4;t++){drawrect(t*60,40,60,21,t==ui_tab?UI_ORANGE:0xf2ead8);drawtext(t*60+7,43,tabs[t],t==ui_tab?0xffffff:UI_INK);if(t)drawrect(t*60,44,1,13,UI_LINE);}
    if(ui_tab==3){
        drawtext(8,72,"POCKETJAVA / MRE",UI_INK);drawtext(8,98,"Java JAR + JAD",UI_INK);
        drawtext(8,126,"2/8: SELECT   5: OPEN",UI_INK);drawtext(8,150,"4/6: CHANGE TAB",UI_INK);drawtext(8,174,"#: RESCAN",UI_INK);
        drawtext(8,202,"IN GAME: * PAUSE",UI_INK);drawtext(8,226,"12000 OPS / 8 MS",UI_ORANGE);drawtext(8,250,"33 MS FRAME TIMER",UI_ORANGE);
    }else{
        int rows=(UI_LIST_BOTTOM-UI_LIST_TOP)/UI_ROW_H;if(rows<1)rows=1;
        if(position<ui_top)ui_top=position;
        if(position>=ui_top+rows)ui_top=position-rows+1;
        if(ui_top<0)ui_top=0;
        int row=0,ordinal=0;
        for(int i=0;i<=count&&row<rows;i++)if(ui_accept(i)){
            if(ordinal++<ui_top)continue;
            ui_row(UI_LIST_TOP+row*UI_ROW_H,i,i==selected);row++;
        }
        if(!total)drawtext(14,108,"NO MATCHING FILES",0x686050);
        ui_scrollbar(UI_LIST_TOP,UI_LIST_BOTTOM,total,ui_top,rows);
        if(status[0])ui_status(status);
        else if(scan_active)drawtext(4,288,"SCANNING...",0x686050);
        else if(scan_limited)drawtext(4,288,"SCAN LIMIT",0x686050);
        else if(selected){preview(line,paths[selected-1],31);drawtext(4,288,line,0x686050);}
    }
    ui_footer("MENU","EXIT");vm_graphic_flush_layer(&layer,1);
}
static void pause_menu(void){
    char s[80];ui_header("PAUSED");preview(s,pj_title(vm),30);drawtext(8,52,s,UI_INK);
    drawrect(14,96,212,103,UI_LINE);drawrect(15,97,210,101,UI_PAPER);drawrect(15,97,210,26,UI_SELECT);
    drawtext(22,103,"5 / *  RESUME",UI_INK);drawtext(22,140,"0  STOP GAME",UI_INK);
    snprintf(s,sizeof(s),"RAM %luK / PEAK %luK",(unsigned long)(pj_memory()/1024),(unsigned long)(pj_peak()/1024));drawtext(8,222,s,0x686050);
    snprintf(s,sizeof(s),"OPS %lu",(unsigned long)pj_instructions(vm));drawtext(8,248,s,0x686050);ui_footer("RESUME","0 STOP");vm_graphic_flush_layer(&layer,1);
}
