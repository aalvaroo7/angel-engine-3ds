#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <limits>

// Diagnostic gameplay only. Evidence-backed order is separate from unverified fixture tuning.
// All values in Fixture (counts, delays, layouts, codes) are synthetic and not original data.
namespace ae::campaign {
enum Feature : unsigned { Fuse=1, Holy=2, Calibration=4, Power=8 };
struct Milestone { const char* name; unsigned flags; const char* abg; const char* beng; };
inline constexpr std::array<Milestone,6> route{{
    {"Operation 1",0,"05:21","03:54"},
    {"Operation 2",Fuse,"16:11","09:22"},
    {"Operation 3",Fuse|Holy|Calibration,"24:54","22:17"},
    {"Operation 4",Fuse|Holy|Calibration|Power,"34:48","42:16"},
    {"Operation 5",Fuse|Holy|Calibration|Power,"42:17","1:06:53"},
    {"REDACTED",Fuse|Holy|Calibration|Power,"48:13","1:29:15"}
}};
enum class Phase : uint8_t { Intro, Terminal, Surgery, Puzzle, Cooldown, Dead, End };
enum class Tool : uint8_t { Syringe, Laser, Maze, Sewing, Sequence };
enum class Command : uint8_t { None, Up, Right, Down, Left, Confirm, Back, ToolNext, Anesthesia, FuseRepair, Calibrate, Restore, HolyWater, Discharge, Restart };
enum class Death : uint8_t { None, Awake, Oxygen, Angel };
inline constexpr const char* tool_names[]={"Syringe","Laser","Maze","Sewing","Sequence*"};
inline constexpr const char* phase_names[]={"INTRO","TERMINAL","SURGERY","PUZZLE","COOLDOWN","FAILED","ROUTE COMPLETE"};
inline constexpr const char* death_names[]={"None","Patient awake","Oxygen depleted","Angel threat"};
struct Fixture {
    static constexpr int patients(unsigned stage){return 1+int(stage/2);}
    static constexpr int wounds(unsigned stage){return 3+int(stage);}
    static constexpr int code(unsigned stage){return int(stage)+1;}
    static constexpr int wake_ms=80000, oxygen_ms=25000, threat_ms=18000;
    static constexpr int fuse_ms=20000, calibration_ms=27000, power_ms=33000, threat_trigger_ms=45000;
    static constexpr int heat_limit=100000, heat_increment=14000, heat_rate=350;
    static constexpr int pulse_ms=1000, hit_start=450, hit_end=850;
};
// 3x3 wound slots, and five diagnostic tools. No imported game content.
struct Game {
    Phase phase=Phase::Intro;
    Death death=Death::None;
    unsigned stage=0;
    int patient=0, wounds_left=0, x=1,y=1, code=0;
    Tool selected=Tool::Syringe, active=Tool::Syringe;
    std::array<bool,9> wounds{};
    int wake=Fixture::wake_ms, oxygen=Fixture::oxygen_ms, heat=0, doses=0;
    int elapsed=0, puzzle_ms=0, threat=0, failures=0, completed=0, cursor=0, progress=0;
    bool fuse=false, reversed=false, blackout=false, threat_active=false;
    bool fuse_fired=false, cal_fired=false, power_fired=false, threat_fired=false;
    std::array<int,4> arrows{};
    int syringe=0, maze_x=0, maze_y=0;
    bool sequence_show=true;
    uint16_t heat_remainder=0; // Thousandths of a heat unit, carried across frames.
    const char* notice="Diagnostic content only";
    unsigned flags() const { return route[stage].flags; }
    bool operating() const { return phase==Phase::Surgery||phase==Phase::Puzzle||phase==Phase::Cooldown; }
    int index() const { return y*3+x; }
    Tool required(int slot) const { return static_cast<Tool>((slot+int(stage)+patient)%5); }
    void die(Death why){phase=Phase::Dead;death=why;notice="B: retry current operation";}
    void begin_patient(){
        wounds.fill(false);wounds_left=Fixture::wounds(stage);
        for(int i=0;i<wounds_left;++i) wounds[(i*4+int(stage)+patient)%9]=true;
        x=y=1;wake=Fixture::wake_ms;doses=0;selected=Tool::Syringe;
        phase=Phase::Surgery;notice="Move arm to a marked slot";
    }
    void begin_operation(){
        patient=0;elapsed=0;heat=0;heat_remainder=0;oxygen=Fixture::oxygen_ms;threat=0;
        fuse=reversed=blackout=threat_active=false;
        fuse_fired=cal_fired=power_fired=threat_fired=false;
        death=Death::None;begin_patient();
    }
    void advance(){
        if(patient+1<Fixture::patients(stage)){++patient;begin_patient();return;}
        if(stage+1==route.size()){phase=Phase::End;notice="End checkpoint; original ending absent";return;}
        ++stage;phase=Phase::Terminal;code=0;notice="Next diagnostic account code";
    }
    void start_puzzle(){
        active=required(index());progress=cursor=puzzle_ms=0;syringe=0;maze_x=maze_y=0;
        arrows={0,1,2,3};sequence_show=true;phase=Phase::Puzzle;notice="Diagnostic puzzle";
    }
    void fail_puzzle(){++failures;phase=Phase::Surgery;notice="Puzzle failed; retry slot";}
    void adjust_heat(int delta){
        const int next=heat+delta;
        if(next<0||next>=Fixture::heat_limit)heat_remainder=0;
        heat=std::clamp(next,0,Fixture::heat_limit);
    }
    void complete_puzzle(){
        if(!wounds[index()]){fail_puzzle();return;}
        wounds[index()]=false;--wounds_left;++completed;adjust_heat(Fixture::heat_increment);
        phase=wounds_left?Phase::Surgery:Phase::Cooldown;progress=0;puzzle_ms=0;
        notice=wounds_left?"Slot treated":"Patient complete; discharge or continue";
    }
    // The caller supplies active time only. Split at state changes, never at render
    // boundaries: a countdown starts at the instant its fault becomes active.
    void tick(int dt){
        if(dt<=0||!operating())return;
        const unsigned features=flags();
        for(;;){
            int step=dt;
            const auto due=[&](Feature feature,bool fired,int at){
                if(!(features&feature)||fired)return false;
                if(elapsed>=at)return true;
                step=std::min(step,at-elapsed);
                return false;
            };
            if(phase!=Phase::Cooldown&&!wake){die(Death::Awake);return;}
            if(due(Fuse,fuse_fired,Fixture::fuse_ms)){fuse_fired=fuse=true;notice="Oxygen fuse failed";}
            if(due(Calibration,cal_fired,Fixture::calibration_ms)){cal_fired=reversed=true;notice="Calibration failed";}
            if(due(Power,power_fired,Fixture::power_ms)){power_fired=blackout=true;notice="Power lost";}
            if(due(Holy,threat_fired,Fixture::threat_trigger_ms)){threat_fired=threat_active=true;threat=Fixture::threat_ms;notice="Angel warning";}
            if(fuse&&!oxygen){die(Death::Oxygen);return;}
            if(threat_active&&!threat){die(Death::Angel);return;}
            if(heat>=Fixture::heat_limit&&!threat_fired){threat_fired=threat_active=true;threat=Fixture::threat_ms;notice="Heat threat";}
            if(!dt)return; // Events at the exact end of the interval are visible to input.

            if(phase!=Phase::Cooldown)step=std::min(step,wake);
            if(fuse)step=std::min(step,oxygen);
            if(threat_active)step=std::min(step,threat);
            if(heat<Fixture::heat_limit){
                const int remaining=(Fixture::heat_limit-heat)*1000-heat_remainder;
                step=std::min(step,(remaining+Fixture::heat_rate-1)/Fixture::heat_rate);
                const int gain=heat_remainder+step*Fixture::heat_rate;
                heat_remainder=static_cast<uint16_t>(gain%1000);
                adjust_heat(gain/1000);
            }
            if(phase!=Phase::Cooldown)wake-=step;
            if(fuse)oxygen-=step;
            else oxygen+=std::min(step,Fixture::oxygen_ms-oxygen);
            if(threat_active)threat-=step;
            // Cooldown can wait indefinitely, even after the last timed event.
            constexpr int max_ms=std::numeric_limits<int>::max();
            elapsed+=std::min(step,max_ms-elapsed);
            if(phase==Phase::Puzzle||phase==Phase::Cooldown)puzzle_ms+=std::min(step,max_ms-puzzle_ms);
            if(phase==Phase::Puzzle&&active==Tool::Sequence&&puzzle_ms>=1800)sequence_show=false;
            dt-=step;
        }
    }
    static int direction(Command c){return c>=Command::Up&&c<=Command::Left?int(c)-int(Command::Up):-1;}
    void puzzle_input(Command c){
        const int d=direction(c);
        if(c==Command::Back){phase=Phase::Surgery;notice="Puzzle cancelled";return;}
        switch(active){
        case Tool::Syringe:
            if(d==0||d==1)syringe=std::min(5,syringe+1);
            if(d==2||d==3)syringe=std::max(0,syringe-1);
            if(c==Command::Confirm){if(syringe==3)complete_puzzle();else fail_puzzle();}break;
        case Tool::Laser:
            if(d==1)cursor=(cursor+1)%4;
            if(d==3)cursor=(cursor+3)%4;
            if(d==0||d==2)arrows[cursor]=(arrows[cursor]+(d==0?1:3))%4;
            if(c==Command::Confirm){if(std::all_of(arrows.begin(),arrows.end(),[](int a){return a==0;}))complete_puzzle();else fail_puzzle();}break;
        case Tool::Maze: {
            constexpr const char* map[]={"...#","##.#","...#",".##."};
            // Goal at (0,3). The disconnected lower-right cell is not a goal.
            if(d<0)break;
            int nx=maze_x+(d==1)-(d==3),ny=maze_y+(d==2)-(d==0);
            if(nx<0||nx>3||ny<0||ny>3||map[ny][nx]=='#'){fail_puzzle();break;}
            maze_x=nx;maze_y=ny;if(nx==0&&ny==3)complete_puzzle();break;}
        case Tool::Sewing:
            if(c==Command::Confirm){const int pos=puzzle_ms%Fixture::pulse_ms;
                if(pos>=Fixture::hit_start&&pos<=Fixture::hit_end){if(++progress==3)complete_puzzle();else puzzle_ms=0;}else fail_puzzle();}break;
        case Tool::Sequence:
            if(!sequence_show&&d>=0){constexpr int seq[]={0,1,2,3};if(d!=seq[progress])fail_puzzle();else if(++progress==4)complete_puzzle();}break;
        }
    }
    void dispatch(Command c){
        if(c==Command::Restart){*this=Game{};return;}
        if(phase==Phase::Intro){if(c==Command::Confirm){phase=Phase::Terminal;notice="Diagnostic account; use code 1";}return;}
        if(phase==Phase::Terminal){
            if(c==Command::Up||c==Command::Right)code=(code+1)%10;
            if(c==Command::Down||c==Command::Left)code=(code+9)%10;
            if(c==Command::Confirm){if(code==Fixture::code(stage))begin_operation();else notice="Incorrect diagnostic code";}return;
        }
        if(phase==Phase::Dead){if(c==Command::Back)begin_operation();return;}
        if(!operating())return;
        if(c==Command::FuseRepair){if(fuse){fuse=false;notice="Oxygen fuse repaired";}return;}
        if(c==Command::Calibrate){if(reversed){reversed=false;notice="Calibration restored";}return;}
        if(c==Command::Restore){if(blackout){blackout=false;notice="Power restored";}return;}
        if(c==Command::HolyWater){if(threat_active&&(flags()&Holy)){threat_active=false;threat=0;notice="Threat repelled";}return;}
        if(c==Command::Anesthesia){if(phase!=Phase::Cooldown&&!blackout){wake=std::min(Fixture::wake_ms,wake+std::max(0,25000-doses*6000));doses=std::min(5,doses+1);notice="Anesthesia; tolerance increases";}return;}
        if(blackout)return;
        if(c==Command::Discharge){if(phase==Phase::Cooldown){adjust_heat(-45000);notice="Diagnostic heat discharge";}return;}
        if(phase==Phase::Cooldown){if(c==Command::Confirm)advance();return;}
        if(reversed){if(c==Command::Up)c=Command::Down;else if(c==Command::Down)c=Command::Up;else if(c==Command::Left)c=Command::Right;else if(c==Command::Right)c=Command::Left;}
        if(phase==Phase::Puzzle){puzzle_input(c);return;}
        if(c==Command::ToolNext){selected=static_cast<Tool>((int(selected)+1)%5);return;}
        const int d=direction(c);
        if(d>=0){x=std::clamp(x+(d==1)-(d==3),0,2);y=std::clamp(y+(d==2)-(d==0),0,2);return;}
        if(c==Command::Confirm&&wounds[index()]){
            if(selected!=required(index())){++failures;notice="Wrong tool (fixture rule)";}else start_puzzle();
        }
    }
};
static_assert(sizeof(Game)<512);
// Same text on desktop and handheld; no original narrative or dialogue.
inline void describe(const Game& g,char* out,std::size_t n){
    char extra[160]{};
    if(g.phase==Phase::Intro)std::snprintf(extra,sizeof(extra),"A: open terminal\nNo original intro video.");
    else if(g.phase==Phase::Terminal)std::snprintf(extra,sizeof(extra),"Code: %d | fixture hint: %d\nArrows: change digit | A: submit",g.code,Fixture::code(g.stage));
    else if(g.phase==Phase::Surgery){char grid[12]{};int k=0;for(int y=0;y<3;++y){for(int x=0;x<3;++x)grid[k++]=g.x==x&&g.y==y?'@':g.wounds[y*3+x]?'*':'.';if(y!=2)grid[k++]='/';}
        std::snprintf(extra,sizeof(extra),"Grid %s | left %d\nTool %s | target %s",grid,g.wounds_left,tool_names[int(g.selected)],g.wounds[g.index()]?tool_names[int(g.required(g.index()))]:"none");}
    else if(g.phase==Phase::Puzzle){switch(g.active){
        case Tool::Syringe:std::snprintf(extra,sizeof(extra),"Syringe: level %d / target 3\nUp/down adjust, A submit",g.syringe);break;
        case Tool::Laser:std::snprintf(extra,sizeof(extra),"Laser: %d %d %d %d | slot %d\nD-pad: left/right select, up/down rotate, A check",g.arrows[0],g.arrows[1],g.arrows[2],g.arrows[3],g.cursor+1);break;
        case Tool::Maze:std::snprintf(extra,sizeof(extra),"Maze (%d,%d) goal (0,3)\n...# / ##.# / ...# / .##.",g.maze_x,g.maze_y);break;
        case Tool::Sewing:std::snprintf(extra,sizeof(extra),"Sewing %d/3 | pulse %d ms\nA at 450-850 ms",g.progress,g.puzzle_ms%Fixture::pulse_ms);break;
        case Tool::Sequence:std::snprintf(extra,sizeof(extra),"Sequence: %s | %d/4\nRepeat with arrows after reveal",g.sequence_show?"U R D L":"hidden",g.progress);break;
    }}else if(g.phase==Phase::Cooldown)std::snprintf(extra,sizeof(extra),"Patient finished\nD: discharge | A: continue");
    else if(g.phase==Phase::Dead)std::snprintf(extra,sizeof(extra),"Cause: %s\nB: retry | restart: intro",death_names[int(g.death)]);
    else std::snprintf(extra,sizeof(extra),"Six milestones traversed.\nNo original ending reproduced.");
    std::snprintf(out,n,"%s | %s\nPatient %d/%d | treated %d\nSleep %d%%  Heat %d%%  O2 %d%%\nFuse %s Cal %s Power %s Threat %s\n%s\n%s\n",route[g.stage].name,phase_names[int(g.phase)],g.patient+1,Fixture::patients(g.stage),g.completed,g.wake*100/Fixture::wake_ms,g.heat/1000,g.oxygen*100/Fixture::oxygen_ms,g.fuse?"BAD":"OK",g.reversed?"BAD":"OK",g.blackout?"OFF":"OK",g.threat_active?"YES":"NO",extra,g.notice);
}
}
