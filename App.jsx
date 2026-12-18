import React,{useState,useEffect} from 'react'
import {createRoot} from 'react-dom/client'
import {ArrowRight,ArrowLeft,Search,LogOut,CalendarDays,Plus,Check,X,Sun,Moon,FolderOpen,UserPlus} from 'lucide-react'

const LIMIT=21
const days=['','Monday','Tuesday','Wednesday','Thursday','Friday','Saturday','Sunday']
const time=n=>String(Math.floor(n/60)).padStart(2,'0')+':'+String(n%60).padStart(2,'0')
const total=cs=>cs.reduce((n,c)=>n+c.credits,0)
const store=(k,v)=>{try{return v===undefined?localStorage.getItem(k):localStorage.setItem(k,v)}catch{return null}}
const Logo=()=><img className="logo" src="/favicon.svg" alt=""/>
let token
function App(){
 const [data,set]=useState(null),[msg,say]=useState(''),[page,go]=useState('Semester')
 const [busy,wait]=useState(false),[dark,setDark]=useState(store('theme')==='dark')
 useEffect(()=>{document.documentElement.dataset.theme=dark?'dark':'light';store('theme',dark?'dark':'light')},[dark])
 async function send(action,fields={}){
  if(busy)return
  wait(true)
  try{
   const r=await fetch('/api',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({...fields,action,token})})
   const result=await r.json()
   if(result.error){say(result.error);return false}
   if(result.token)token=result.token
   set(result.data);say(result.message)
   if(result.token)go(result.data.admin?'Manage':'Semester')
   return true
  }catch{say('Check the local server and try again.')}
  finally{wait(false)}
 }
 const theme=<button className="icon" aria-label="Switch theme" title={dark?'Light theme':'Dark theme'} onClick={()=>setDark(!dark)}>{dark?<Sun size={18}/>:<Moon size={18}/>}</button>
 return <><header><div className="brand"><Logo/>Course Registration Book</div>
 {data?<><nav>{(data.admin?['Manage','Reports','Students']:['Semester','Catalog','Timetable','Records']).map(p=><button key={p} className={page===p?'on':''} onClick={()=>{go(p);say('')}}>{p}</button>)}</nav>
 <div className="row">{theme}<button onClick={()=>send('logout')}>{data.name} <LogOut size={17}/></button></div></>:<div className="row"><small>GIKI · FALL 2026</small>{theme}</div>}</header>
 {msg&&<button role="status" className="toast" onClick={()=>say('')}>{msg}<X size={18}/></button>}
 <fieldset disabled={busy}>{data?<Portal {...{data,send,page,go}}/>:<Login send={send}/>}</fieldset></>
}
function Login({send}){
 const [mode,change]=useState('login')
 const admin=mode==='admin',register=mode==='register'
 return <main className="login">
 <section className="sky"><small>GIK INSTITUTE / COURSE REGISTRATION</small>
 <h1>Make the<br/>semester <em>yours.</em></h1>
 <img src="/campus.svg" alt="Illustrated campus with a clock tower and a smiling sun"/></section>
 <section className="signin">
 <div className="tabs">{[['login','Sign in'],['register','Create account'],['admin','Admin']].map(([m,t])=><button key={m} className={mode===m?'on':''} onClick={()=>change(m)}>{t}</button>)}</div>
 <h2>{register?'Create account':admin?'Admin sign in':'Welcome back!'}</h2>
 <form key={mode} onSubmit={e=>{e.preventDefault();send(mode,Object.fromEntries(new FormData(e.target)))}}>
 {!admin&&<label>Registration no.<input name="id" required pattern="2025[0-9]{3}" title="2025 followed by 3 digits, e.g. 2025066" placeholder="e.g. 2025066"/></label>}
 {register&&<label>Full name<input name="name" required placeholder="e.g. Afifah Sheikh"/></label>}
 <label>Password<input name="password" type="password" required placeholder="Enter password"/></label>
 <button className="primary">{register?'Create account':'Sign in'} {register?<UserPlus/>:<ArrowRight/>}</button></form>
 {!register&&<aside><small>DEMO ACCESS</small>{admin?'Password · admin123':'Reg no 2025066 (Afifah Sheikh) · Password demo'}</aside>}
 </section></main>
}
function Portal({data,send,page,go}){
 const {courses,admin,name}=data
 const [sem,choose]=useState(+store('sem')||0)
 const [query,search]=useState(''),[filter,pick]=useState('All'),[selected,select]=useState('')
 const current=courses.filter(c=>c.current),done=courses.filter(c=>c.completed)
 const queue=courses.filter(c=>c.position),used=total(current)
 const visible=courses.filter(c=>(admin||c.semester===sem)&&(c.code.toLowerCase().includes(query.toLowerCase())||c.title.toLowerCase().includes(query.toLowerCase())) &&
 (filter==='All'||filter==='Open'&&c.enrolled<c.capacity||filter==='Enrolled'&&c.current||filter==='Waiting'&&c.position))
 const course=courses.find(c=>c.code===selected)
 function open(n){choose(n);store('sem',n);go('Catalog')}
 if(!admin&&(page==='Semester'||page==='Catalog'&&!sem))return <main><div className="row"><h2>Choose your semester</h2><small>{used} / {LIMIT} CREDITS USED</small></div>
 <p className="hint">Pick a folder to see the GIKI BS Software Engineering courses offered in that semester.</p>
 <div className="folders">{[1,2].map(n=>{const cs=courses.filter(c=>c.semester===n)
  return <button key={n} className={'paper folder'+(sem===n?' on':'')} onClick={()=>open(n)}><FolderOpen size={44}/>
  <h3>Semester {n}</h3><span>{cs.length} courses · {total(cs)} credit hours</span><span className="chips">{cs.map(c=><b key={c.code} className="chip">{c.code}</b>)}</span></button>})}</div></main>
 return <main><section className="banner sky"><div><small>FALL 2026 / {admin?'ADMIN':'REG NO '+data.id}</small>
 <h2>{admin?'Course desk':'Hi, '+name+'!'}</h2>
 <b>{admin?courses.length+' courses · '+data.users.length+' students':used+' / '+LIMIT+' credit hours · '+current.length+' enrolled · '+queue.length+' waiting'}</b>
 {!admin&&<div className="meter"><span style={{width:Math.min(100,used/LIMIT*100)+'%'}}/></div>}</div>
 <img src="/campus.svg" alt=""/></section>
 <div className="row"><h2>{page==='Catalog'?(admin?'All courses':'Semester '+sem+' courses'):page==='Records'?'My records':page}</h2>
 {page==='Catalog'&&!admin&&<button onClick={()=>go('Semester')}><ArrowLeft/> Change semester</button>}
 {page==='Manage'&&<button className="primary" onClick={()=>select('+new')}><Plus/> Add course</button>}</div>
 {page==='Timetable'?<Schedule current={current}/>:page==='Records'?<Records {...{data,current,done,queue,send}}/>:page==='Reports'?<>
 {courses.map(c=><section key={c.code} className="paper"><h3>{c.code} · {c.title} <small>SEM {c.semester}</small></h3>
 <p>{c.enrolled} enrolled / {c.capacity} seats · {c.capacity-c.enrolled} free · {c.waiting} waiting</p>
 {['roster','queue'].map(k=><p key={k}><b>{k==='queue'?'Queue in order':'Roster'} · </b>{c[k].map(id=>id+' '+data.users.find(u=>u.id===id)?.name).join(', ')||'Empty'}</p>)}</section>)}</>:page==='Students'?<>
 {data.users.map(u=><section key={u.id} className="paper"><h3>{u.id} · {u.name}</h3>
 {[['Current',u.current],['Completed',u.completed]].map(([t,list])=><p key={t}><b>{t} ({total(courses.filter(c=>list.includes(c.code)))} cr) · </b>{list.join(', ')||'none'}</p>)}</section>)}</>:<>
 <div className="tools"><label className="search"><Search/><input aria-label="Search" placeholder="Search code or title" value={query} onChange={e=>search(e.target.value)}/></label>
 {!admin&&['All','Open','Enrolled','Waiting'].map(f=><button key={f} className={filter===f?'on':''} onClick={()=>pick(f)}>{f}</button>)}</div>
 <div className="grid">{visible.map(c=>{
 const full=c.enrolled>=c.capacity,left=c.capacity-c.enrolled,over=!c.current&&used+c.credits>LIMIT
 const missing=c.needs.filter(n=>!courses.find(x=>x.code===n)?.completed)
 return <article className="paper card" key={c.code}>
 <div className="row"><b className="chip code">{c.code}</b><em className="cr">{c.credits} cr</em></div>
 <h3>{c.title}</h3>
 <p className="muted">{c.slots.map(([d,s,e])=>days[d].slice(0,3)+' · '+time(s)+'–'+time(e)).join('  |  ')}</p>
 <div className="bar"><span style={{width:(c.enrolled/c.capacity*100)+'%'}}/></div>
 <b className="seats">{left} of {c.capacity} seats left{c.waiting?' · '+c.waiting+' waiting':''}</b>
 <div className="chips">{c.needs.length?c.needs.map(n=>{const ok=!missing.includes(n)||admin
  return <b key={n} className={'chip '+(ok?'ok':'no')}>{admin?'':ok?'✓ ':'✗ '}{n}</b>}):<b className="chip none">no prereqs</b>}</div>
 {admin?<button onClick={()=>select(c.code)}>Manage <ArrowRight/></button>:
 <button disabled={c.completed||!!c.position||over} className={c.current?'':'primary'} onClick={()=>{
 send(c.current?'drop':'enroll',{code:c.code})
 }}>{c.completed?'Completed':c.current?'Drop course':c.position?'Waiting · #'+c.position:over?'Over '+LIMIT+' credit limit':full?'Join waiting list':'Enroll'}{c.completed?<Check/>:c.current?<X/>:<Plus/>}</button>}
 </article>})}</div>{!visible.length&&<p>No courses match. Change the search or filter.</p>}</>}
 {admin&&selected&&<Editor key={selected} {...{course,data,send}} close={()=>select('')}/>}</main>
}
function Records({data,current,done,queue,send}){
 return <div className="records"><section className="paper idcard"><small>STUDENT ID</small>
 <div className="row"><b className="avatar">{data.name[0]}</b><div><h3>{data.name}</h3><code>{data.id}</code><p>{total(current)} / {LIMIT} credit hours this term</p></div></div></section>
 <section className="paper">{[['Current courses',current],['Completed courses',done],['Waiting lists',queue]].map(([t,cs],i)=><div key={t}>
 <h3>{t} · {i===2?cs.length:total(cs)+' cr'}</h3>
 {cs.length?<ul className="list">{cs.map(c=><li key={c.code}><b className="chip code">{c.code}</b><span>{c.title}<small>{i===2?'POSITION #'+c.position:c.credits+' CR'}</small></span>
 {i===0?<button onClick={()=>send('drop',{code:c.code})}>Drop <X size={16}/></button>:i===1?<Check size={20}/>:null}</li>)}</ul>:<p>none</p>}</div>)}</section></div>
}
function Schedule({current}){
 const slots=current.flatMap(c=>c.slots.map(([d,s,e])=>({d,s,e,c}))).sort((a,b)=>a.d-b.d||a.s-b.s)
 return slots.length?days.map((day,i)=>{
 const list=slots.filter(x=>x.d===i)
 return list.length?<section key={day} className="paper"><h3><CalendarDays/> {day}</h3>
 {list.map(({s,e,c})=><p key={c.code+s}><b>{time(s)}–{time(e)}</b> · {c.code} · {c.title}</p>)}</section>:null
 }):<p>Enroll in a course to see your week.</p>
}
function Editor({course:c,data,send,close}){
 const [op,choose]=useState(c?'capacity':'add'),[count,resize]=useState(c?.slots.length||1)
 const edit=op==='add'||op==='edit'
 async function submit(e){
  e.preventDefault()
  const b=Object.fromEntries(new FormData(e.target))
  if(c)b.code=c.code
  for(const k of ['credits','semester','capacity'])if(k in b)b[k]=+b[k]
  if(edit)b.slots=Array.from({length:count},(_,i)=>['day','start','end'].map(k=>+b[k+i]))
    if(await send(op,b))close()
 }
 return <div className="shade"><section className="paper editor" role="dialog">
 <div className="row"><h3>{c?.code||'Add course'}</h3><button onClick={close}><X/></button></div>
 {c&&<select aria-label="Action" value={op} onChange={e=>choose(e.target.value)}>{Object.entries({capacity:'Change capacity',edit:'Edit details',require:'Add prerequisite',remove:'Remove prerequisite',complete:'Record completion',delete:'Delete course'}).map(([k,v])=><option key={k} value={k}>{v}</option>)}</select>}
 <form key={op} onSubmit={submit}>
 {edit&&['code','title','dept','credits','semester'].map((k,i)=>c&&i===0?null:<label key={k}>{['Code','Title','Department','Credits (1–21)','Semester (1–2)'][i]}<input required name={k} type={i>2?'number':'text'} min={i>2?1:undefined} max={i===4?2:i===3?LIMIT:undefined} defaultValue={c?.[k]}/></label>)}
 {(edit||op==='capacity')&&<label>Capacity<input type="number" name="capacity" min={c?.enrolled||1} required defaultValue={c?.capacity}/></label>}
 {edit&&<><label>Weekly meetings<select value={count} onChange={e=>resize(+e.target.value)}>{[1,2,3].map(n=><option key={n}>{n}</option>)}</select></label>
 <small>DAY / START / END · MINUTES FROM MIDNIGHT (540 = 9 AM)</small>
 {Array.from({length:count},(_,i)=><div className="row" key={i}><select aria-label="Day" name={'day'+i} defaultValue={c?.slots[i]?.[0]||1}>{days.slice(1).map((d,j)=><option key={d} value={j+1}>{d}</option>)}</select>
 {['start','end'].map((k,j)=><input key={k} aria-label={k} type="number" required name={k+i} defaultValue={c?.slots[i]?.[j+1]}/>)}</div>)}</>}
 {['require','remove','complete'].includes(op)&&<select aria-label="Student or requirement" name="other" required>
 {op==='complete'?data.users.map(u=><option key={u.id} value={u.id}>{u.id} · {u.name}</option>):(op==='remove'?c.needs:data.courses.map(x=>x.code)).map(x=><option key={x}>{x}</option>)}</select>}
 <button className="primary">{op==='delete'?'Delete':'Save changes'}</button></form>
 </section></div>
}
createRoot(document.getElementById('root')).render(<App/>)
