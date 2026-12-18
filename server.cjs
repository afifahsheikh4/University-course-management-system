// Local adapter. Each request runs one menu sequence in the C++ program.
const fs = require('fs'), http = require('http'), {execFile} = require('child_process')
const {spawnSync} = require('child_process')
process.chdir(__dirname)
const host = '127.0.0.1:3287'
let session
function check(ok, message='Invalid input') {
  if (!ok) throw Error(message)
}
function field(value) {
  check(typeof value==='string' && value.trim() && !/[,\x00-\x1f]/.test(value))
  return value
}
function num(n,min,max) {
  check(Number.isInteger(n) && n>=min && n<=max, 'Check the numeric fields and meeting times.')
  return n
}
function rows(file) {
  return fs.readFileSync('data/'+file+'.csv','utf8').split(/\r?\n/).filter(Boolean).map(s=>s.split(','))
}
function snapshot() {
  const {admin,id,name} = session
  const users=rows('students'), done=rows('completed'), current=rows('enrollments')
  const waiting=rows('waitlists'), needs=rows('prereqs')
  const ids=(pairs,code)=>pairs.filter(r=>r[1]===code).map(r=>r[0])
  const courses=rows('courses').sort().map(([code,title,dept,credits,semester,capacity,count,...times])=>{
    const roster=ids(current,code), queue=ids(waiting,code)
    const slots=Array.from({length:+count},(_,i)=>times.slice(i*3,i*3+3).map(Number))
    return {code,title,dept,credits:+credits,semester:+semester,capacity:+capacity,slots,
      needs:ids(needs,code), enrolled:roster.length, waiting:queue.length,
      current:roster.includes(id),completed:ids(done,code).includes(id),position:queue.indexOf(id)+1,
      roster:admin?roster:undefined,queue:admin?queue:undefined}
  })
  return {admin,id,name,courses,users:admin?users.map(([id,name])=>({id,name,current:current.filter(r=>r[0]===id).map(r=>r[1]),completed:done.filter(r=>r[0]===id).map(r=>r[1])})):undefined}
}
function run(...lines) {
  const p=spawnSync('./registration.exe',[],{input:lines.join('\n')+'\n',encoding:'utf8',windowsHide:true})
  check(p.status===0 && !p.stderr,p.stderr || 'Cannot run registration.exe')
  return p.stdout
}
function api(b) {
  const a=b.action
  if(a==='logout'){ session=null; return {} }
  if(['register','login','admin'].includes(a)){
    const admin=a==='admin', id=admin?'':field(b.id), password=field(b.password)
    if(a==='register') check(/^2025\d{3}$/.test(id),'Reg no must be 2025 followed by 3 digits, e.g. 2025066')
    if(a==='register') check(run(1,2,id,field(b.name),password).includes('Account created.'),'This reg no already has an account')
    const keys=admin?[2,password]:[1,1,id,password]
    const user=rows('students').find(r=>r[0]===id)
    const out=run(...keys)
    check(out.includes(admin?'2 Add course':'2 Enroll in a course'),'Invalid reg no or password')
    session={admin,id,name:admin?'Admin':user[1],keys,token:require('crypto').randomUUID()}
    return {token:session.token,data:snapshot(),message:admin?'':user[3]?.replace(/^ \| /,'')}
  }
  check(session && session.token===b.token,'Session ended. Sign in again.')
  const code=field(b.code), c=snapshot().courses.find(x=>x.code===code)
  let keys
  if(!session.admin) {
    check(c && ['enroll','drop'].includes(a))
    const full=c.enrolled>=c.capacity
    keys=[a==='drop'?3:2,code]
    if(a==='enroll' && full && !c.position) keys.push(1)
  } else {
    const op={add:2,edit:3,delete:4,capacity:5,require:6,remove:7,complete:8}[a]
    check(Number.isInteger(op) && (op===2?!c:c),'Unknown or duplicate course')
    keys=[op,code]
    if(op===2 || op===3){
      check(!c || (!c.enrolled && !c.waiting && !rows('completed').some(r=>r[1]===code)),'Course has activity or history')
      keys.push(field(b.title),field(b.dept),num(b.credits,1,21),num(b.semester,1,2),
        num(b.capacity,1,10000),num(b.slots.length,1,3))
      for(const [i,[d,s,e]] of b.slots.entries()){
        check(!b.slots.slice(0,i).some(([day,start,end])=>d===day && s<end && start<e),'Meetings overlap')
        keys.push(num(d,1,7),num(s,0,1439),num(e,s+1,1440))
      }
    }
    if(op===5) keys.push(num(b.capacity,Math.max(1,c.enrolled),10000))
    if(op>=6){
      check(op===8 || (!c.enrolled && !c.waiting),'Active course. Only capacity can change.')
      keys.push(field(b.other))
    }
  }
  const out=run(...session.keys,...keys)
  const message=out.split('\n').filter(l=>/Course code: |Reg no: |Capacity: |^Missing prerequisite|^Waiting student/.test(l) && !/Password: /.test(l))
    .map(l=>l.split(': ').pop()).filter(Boolean).join(' ')
  return {data:snapshot(),message:message || 'Saved'}
}
const types={'/':'text/html','/app.js':'text/javascript','/style.css':'text/css','/font.woff2':'font/woff2','/campus.svg':'image/svg+xml','/favicon.svg':'image/svg+xml'}
http.createServer((req,res)=>{
  if(req.headers.host!==host){res.writeHead(403);return res.end()}
  res.setHeader('Cache-Control','no-store')
  if(req.method==='GET' && Object.hasOwn(types,req.url)){
    res.setHeader('Content-Type',types[req.url])
    return res.end(fs.readFileSync('web'+(req.url==='/'?'/index.html':req.url)))
  }
  if(req.url!=='/api'||req.method!=='POST'||req.headers.origin!=='http://'+host){
    res.writeHead(403);return res.end()
  }
  let body=''
  req.setEncoding('utf8')
  req.on('data',s=>{body+=s;if(body.length>20000)req.destroy()})
  req.on('end',()=>{
    res.setHeader('Content-Type','application/json')
    try {res.end(JSON.stringify(api(JSON.parse(body))))}
    catch(e){res.end(JSON.stringify({error:e.message}))}
  })
}).listen(3287,'127.0.0.1',()=>{ console.log('Course Registration Book running at http://'+host+'  |  Ctrl+C to stop'); if(process.argv.includes('--open')) execFile('explorer.exe',['http://'+host]) })

