// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 imtracehi
import { readFileSync } from 'fs';
import { execSync } from 'child_process';
import { Simulator, GPIOPinState } from 'rp2040js';
import { bootromB1 } from './bootrom.mjs';

// A simulated camera around the real program: shutter and magnet, take-up motor, and a growing roll of film.
const HERE=new URL('.',import.meta.url).pathname;
export const FIRMWARE=process.env.FIRMWARE_DIR||HERE+'../build';
const NM=process.env.NM||'arm-none-eabi-nm';
const STEPS=1600;
export function symbols(elf){ const m={}; for(const l of execSync(`${NM} ${elf}`).toString().split('\n')){const p=l.split(' '); if(p[2]) m[p[2]]=parseInt(p[0],16);} return m; }
function preset(i0){ const b=new Uint8Array(4096).fill(0xff), d=new DataView(b.buffer); d.setUint32(0,0x38726567,true); d.setFloat32(4,i0,true); d.setFloat32(8,0.15,true); let c=0x5a5a1234; for(let i=0;i<3;i++) c=Math.imul(c^d.getUint32(i*4,true),16777619)>>>0; d.setUint32(12,c,true); return b; }
export class Rig {
  constructor(o={}) {
    this.dir=o.dir||FIRMWARE;
    this.sym=symbols(`${this.dir}/regular-8-camera.elf`);
    this.flash=o.flash||(o.down||o.fresh?null:preset(o.i0??0.040));
    this.angle=o.angle??500;            // steps, 0 = magnet centred at the sensor
    this.dial=o.dial??0.5; this.down=o.down??false;
    this.shaftOk=true; this.sensorOk=true; this.sensorStuck=false;
    this.tu={ke:o.ke??33.8, i0:o.i0??0.040, R:o.R??20.5, L:o.L??0.003, w:0, r:o.r??14, film:o.film??false, slack:0, hold:false, wire:true, on:false, tens:0, drag:0, maxT:0, minT:9, sumT:0, nT:0};
    this.grip=o.grip??0.35;
    this.en=true; this.steps=0; this.times=[]; this.log=[]; this.led=[]; this.keep=true;
    this.stepping=0; this.lastStep=0; this.rate=0; this.watchdog=0; this.saves=0;
    this.watchLight=!!o.light; this.pc=0; this.boot();
  }
  boot(){
    const sim=this.sim=new Simulator(); const mcu=this.mcu=sim.rp2040;
    mcu.logger={debug(){},info(){},warn(){},error(){}};
    mcu.loadBootrom(bootromB1);
    const u=readFileSync(`${this.dir}/regular-8-camera.uf2`);
    for(let i=0;i<u.length;i+=512){const a=u.readUInt32LE(i+12)-0x10000000; mcu.flash.set(u.subarray(i+32,i+32+u.readUInt32LE(i+16)),a);}
    if(this.flash) mcu.flash.set(this.flash,0x1ff000);
    mcu.core.PC=0x10000000;
    (mcu.watchdog||mcu.peripherals[0x40058]).onWatchdogTrigger=()=>{ this.watchdog=this.t; throw new Error('watchdog'); };
    this.en=true; this.last=0;
    mcu.gpio[4].addListener(s=>{ const off= s!==GPIOPinState.Low; if(off!==this.en){this.en=off; this.log.push([this.t,off?'motor off':'motor on']);} });
    mcu.gpio[2].addListener((s,o)=>{ if(s===GPIOPinState.High) this.onStep(); });
    for(const p of [6,7]) mcu.gpio[p].addListener(s=>{ this.physics(); this['p'+p]= s===GPIOPinState.High; this.tu.on=!!(this.p6&&!this.p7); this.tu.low=!!(this.p6&&this.p7); this.tu.back=!!(!this.p6&&this.p7); if(this.tu.back) this.reversed=(this.reversed||0)+1; });
    let bits=0,n=0,rise=0,lastEdge=0;
    mcu.gpio[16].addListener(s=>{ const t=this.ns; if(s===GPIOPinState.High){rise=t;} else if(rise){ if(t-lastEdge>50000){bits=0;n=0;} lastEdge=t; bits=(bits*2+((t-rise)>550?1:0)); n++; if(n===24){this.led.push([this.t,bits]);bits=0;n=0;} } });
    if(this.watchLight){ const p=mcu.pio[0]; p.run=()=>{}; }
    this.inputs();
  }
  get ns(){return this.sim.clock.nanos;} get t(){return this.sim.clock.nanos/1e9;}
  onStep(){
    this.steps++; const t=this.ns; if(this.keep) this.times.push(t);
    this.rate=1e9/(t-this.lastStep||1e9); this.lastStep=t;
    if(!this.en && this.shaftOk) this.angle=(this.angle+1)%STEPS;
    this.inputs();
  }
  near(){ const a=((this.angle+STEPS/2)%STEPS)-STEPS/2; return Math.abs(a)<=65; }
  inputs(){ const g=this.mcu.gpio; g[8].setInputValue(!( (this.sensorOk&&this.near())||this.sensorStuck )); g[9].setInputValue(!this.down); }
  physics(){
    const t=this.t, m=this.tu; let dt=t-(this.pt??t); this.pt=t; if(dt<=0) return;
    const kt=0.196, J=+(process.env.J||5.6e-5), rad=2*Math.PI/60;
    while(dt>0){ const h=Math.min(dt,4e-5); dt-=h;
      const E=m.w/rad/m.ke; let I=m.I||0; const drive=m.on?4.9:m.low?0:(I>0?-0.7:5.6); if(m.on||m.low||I!==0){ const Iinf=(drive-E)/m.R; I=Iinf+(I-Iinf)*Math.exp(-h*m.R/(m.L||0.003)); if(!m.on&&!m.low&&(I*(m.I||0)<=0)) I=0; } m.I=I;
      const v=(!this.en&&this.shaftOk&&(t-this.lastStep/1e9)<0.002)? this.rate*3.81/STEPS:0;
      let T=kt*I, load=kt*m.i0;
      if(m.film){ m.slack+=(v-m.w*m.r)*h; if(m.slack<0){ let f=Math.min(-m.slack*0.6,this.grip); if(-m.slack*0.6>this.grip){ m.drag+= -m.slack-this.grip/0.6; m.slack=-this.grip/0.6; } m.tens=f; T-=f*m.r/1000; } else m.tens=0;
        if(this.meas){m.maxT=Math.max(m.maxT,m.tens);m.minT=Math.min(m.minT,m.tens);m.sumT+=m.tens;m.nT++; m.maxS=Math.max(m.maxS??-9,m.slack);} }
      const free=m.w+T/J*h; const fr=load/J*h; m.w= Math.abs(free)<=fr?0:free-Math.sign(free)*fr; if(m.hold) m.w=0; if(m.grow) m.r=Math.sqrt(m.r*m.r+v*h*0.15/Math.PI); m.i2=(m.i2||0)+I*I*h; m.ti=(m.ti||0)+h;
    }
    const E=Math.abs(m.w)/rad/m.ke; const volts=m.wire?(m.on?4.9:m.low?0:(m.I>0?0:E))/2:0;
    this.mcu.adc.channelValues[1]=Math.min(4095,Math.round(volts/3.3*4096));
    this.mcu.adc.channelValues[0]=Math.round(this.dial*4095);
  }
  run(sec){
    const {clock}=this.sim, mcu=this.mcu, core=mcu.core, end=this.ns+sec*1e9; let next=0;
    const er=this.sym.flash_range_erase, pr=this.sym.flash_range_program;
    while(this.ns<end){
      if(core.waiting){ clock.tick(Math.max(1,clock.nanosToNextAlarm)); }
      else {
        const pc=core.PC;
        if(pc===er){ mcu.flash.fill(0xff,core.registers[0],core.registers[0]+core.registers[1]); clock.tick(50e6); core.PC=core.registers[14]&~1; this.saves++; if(!this.en) this.log.push([this.t,'SAVED WHILE MOTOR ON']); continue; }
        if(pc===pr){ const [a,s,n]=core.registers; for(let i=0;i<n;i++) mcu.flash[a+i]&=mcu.readUint8(s+i); core.PC=core.registers[14]&~1; continue; }
        const c=core.executeInstruction(); clock.tick(c*1e9/mcu.clkSys); if(this.watchLight&&!mcu.pio[0].stopped){ this.pcy=(this.pcy||0)+c; while(this.pcy>=9){this.pcy-=9; const m=mcu.pio[0].machines[0]; if(m.enabled&&m.clockDivInt===9){m.step(); mcu.pio[0].checkChangedPins();}} }
      }
      if(this.ns>=next){ this.physics(); this.inputs(); next=this.ns+2e5; }
    }
  }
  press(d){this.down=d;this.inputs();}
  f32(n){const b=new DataView(new ArrayBuffer(4)); b.setUint32(0,this.mcu.readUint32(this.sym[n])); return b.getFloat32(0);}
  u8(n){return this.mcu.readUint8(this.sym[n]);} u16(n){return this.mcu.readUint16(this.sym[n]);} u32(n){return this.mcu.readUint32(this.sym[n]);}
}
