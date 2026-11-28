#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>

// Select "LOLIN(WEMOS) D1 R2 & mini" in the ESP8266 board package.
const char *AP_NAME = "Pocket Playground";
// Leave empty for an open AP, or use an 8–63 character password.
const char *AP_PASSWORD = "";
const IPAddress portalIP(192, 168, 4, 1);
DNSServer dns;
ESP8266WebServer server(80);

const char PAGE[] PROGMEM = R"PORTAL(
<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#14132b">
<title>Pocket Playground</title>
<style>
:root{color-scheme:dark;--accent:#b1ff7a}*{box-sizing:border-box}body{margin:0;background:#14132b;color:#f8f6ff;font:16px system-ui,-apple-system,sans-serif;min-height:100vh}main{max-width:480px;margin:auto;padding:24px 20px 40px;padding-bottom:max(40px,env(safe-area-inset-bottom))}header{display:flex;justify-content:space-between;align-items:center;font-size:13px;font-weight:700}.status{color:var(--accent);background:#ffffff0c;padding:8px 12px;border-radius:30px}.eyebrow{color:#c7b7ff;letter-spacing:3px;font-size:11px;font-weight:800;margin-top:34px}h1{font-size:clamp(42px,12vw,60px);line-height:1.02;letter-spacing:-3px;margin:12px 0 18px}h1 span{color:var(--accent)}.intro{color:#c4c0d9;line-height:1.6}.orb{width:135px;height:135px;border-radius:40%;background:linear-gradient(140deg,#b1ff7a,#7fe9ff 45%,#c394ff);margin:28px auto;box-shadow:0 0 60px #ae88ff40;display:grid;place-items:center;font-size:52px;transform:rotate(-8deg);cursor:pointer;touch-action:manipulation;border:0;color:#14132b}.orb:active{transform:rotate(8deg) scale(.92)}.card{border:1px solid #ffffff18;background:#211f3c;border-radius:24px;padding:20px;margin:16px 0}.label{font-size:11px;font-weight:800;letter-spacing:2px;color:#aaa4c5}h2{font-size:22px;letter-spacing:-.5px;margin:10px 0 16px}button{font:inherit;cursor:pointer;min-height:48px;border:0;border-radius:14px;padding:12px 16px}button:focus-visible,input:focus-visible{outline:3px solid #7fe9ff;outline-offset:4px}.moods{display:flex;gap:8px}.moods button{flex:1;background:#ffffff09;color:white;font-size:27px;border:2px solid transparent}.moods button[aria-pressed=true]{border-color:var(--accent);background:#b1ff7a15}.primary{width:100%;background:var(--accent);color:#18202a;font-weight:800}.secondary{background:#36314f;color:white;width:100%;margin-top:10px}.message{line-height:1.5;color:#d4cee9;min-height:48px;margin:14px 0 0}.row{display:flex;justify-content:space-between;align-items:center;gap:12px}.badge{background:#be98ff;color:#241737;padding:6px 10px;border-radius:10px;font-size:12px;font-weight:800}.pad{position:relative;overflow:hidden;width:100%;height:125px;background:linear-gradient(115deg,#6149b6,#386d8a);color:white;font-weight:800;font-size:20px;margin-top:14px;touch-action:manipulation}.spark{position:absolute;pointer-events:none;font-size:28px;animation:pop .7s ease-out forwards}@keyframes pop{to{transform:translateY(-90px) rotate(60deg);opacity:0}}input[type=range]{width:100%;accent-color:var(--accent);margin:18px 0;min-height:36px}footer{text-align:center;color:#aaa4c5;font-size:12px;line-height:1.7;margin-top:24px}.tiny{font-size:12px;color:#aaa4c5}@media(prefers-reduced-motion:reduce){.spark{animation:none}.orb{transform:none}}
</style></head><body><main>
<header><span>✳ POCKET PLAYGROUND</span><span class="status">● You're here</span></header>
<p class="eyebrow">A LITTLE OFFLINE ESCAPE</p><h1>No internet.<br><span>All good vibes.</span></h1>
<p class="intro">You found a tiny world inside a Wi-Fi chip. Stay a minute. Make a little magic.</p>
<button class="orb" id="orb" aria-label="Change the playground mascot">✦</button>
<section class="card"><div class="label">01 / VIBE CHECK</div><h2>What's your frequency?</h2>
<div class="moods" role="group" aria-label="Choose your mood"><button data-mood="Chill" aria-label="Chill" aria-pressed="false">😌</button><button data-mood="Curious" aria-label="Curious" aria-pressed="false">👀</button><button data-mood="Electric" aria-label="Electric" aria-pressed="false">⚡</button><button data-mood="Cosmic" aria-label="Cosmic" aria-pressed="false">🪐</button></div>
<p id="moodText" class="message" aria-live="polite">Pick a mood. This little universe will match your energy.</p></section>
<section class="card"><div class="label">02 / POCKET FORTUNE</div><h2>A message from the universe</h2><button class="primary" id="fortune">Reveal my fortune ↗</button><p class="message" id="fortuneText" aria-live="polite">One tiny prediction. Zero scientific credibility.</p></section>
<section class="card"><div class="row"><div><div class="label">03 / JOY GENERATOR</div><h2 style="margin-bottom:0">Tap into happy.</h2></div><span class="badge" id="score" aria-live="polite">0 joy</span></div><button class="pad" id="pad">Tap for a little ✨</button><button class="secondary" id="reset">Start fresh</button></section>
<section class="card"><div class="label">04 / REAL-WORLD MAGIC</div><h2><label for="glow">Set the board's glow</label></h2><input id="glow" type="range" min="0" max="100" value="0"><div class="row"><span class="tiny">Built-in blue LED</span><output id="level" for="glow">0%</output></div><p id="hardware" class="tiny" aria-live="polite">Slide to control the actual D1 Mini.</p></section>
<footer>Made of pixels, radio waves & a little curiosity.<br>Local playground • No internet or sign-in required.<br>Nothing you type is collected. Mood and joy stay on this page.</footer>
</main><script>
const $=id=>document.getElementById(id);
const colors=['#7fe9ff','#c394ff','#b1ff7a','#ffb3d9'];
document.querySelectorAll('[data-mood]').forEach((b,i)=>b.onclick=()=>{document.querySelectorAll('[data-mood]').forEach(x=>x.setAttribute('aria-pressed','false'));b.setAttribute('aria-pressed','true');document.documentElement.style.setProperty('--accent',colors[i]);$('moodText').textContent=['Slow down. You have officially entered the chill zone.','Stay curious. The best discoveries start with “what if?”','Big spark energy. Go make something wonderful.','Somewhere in the cosmos, a tiny Wi-Fi chip believes in you.'][i]});
const fortunes=['A small adventure is closer than you think.','Your next great idea will arrive while doing something ordinary.','Someone will smile because of you today.','A fresh start can be as small as one deep breath.','The universe recommends a snack break.','You will finally remember why you walked into that room.','Your curiosity is taking you somewhere good.'];
let last=-1;$('fortune').onclick=()=>{let n;do{n=Math.floor(Math.random()*fortunes.length)}while(n===last);last=n;$('fortuneText').textContent='✦ '+fortunes[n];$('fortune').textContent='Another little prophecy ↗'};
let joy=0;$('pad').onclick=e=>{joy++;$('score').textContent=joy+' joy';const s=document.createElement('span');s.className='spark';s.textContent=['✨','💜','🌈','✦'][joy%4];const r=$('pad').getBoundingClientRect();s.style.left=(e.detail?Math.max(0,Math.min(r.width-30,e.clientX-r.left)):r.width/2)+'px';s.style.top='55px';$('pad').appendChild(s);setTimeout(()=>s.remove(),750)};
$('reset').onclick=()=>{joy=0;$('score').textContent='0 joy'};
const faces=['✦','☻','✿','☀','⚡'];let face=0;$('orb').onclick=()=>{$('orb').textContent=faces[++face%faces.length]};
// Serialize requests so a slow connection cannot apply an old value last.
let wanted=0,sending=false,applied=0;
async function setGlow(){if(sending)return;sending=true;try{while(wanted!==applied){const value=wanted;const res=await fetch('/api/led?value='+value,{method:'POST',cache:'no-store'});if(!res.ok)throw Error();applied=value;$('hardware').textContent='The board is glowing at '+value+'%.'}}catch(e){$('hardware').textContent='Could not reach the board. Move the slider to retry.'}finally{sending=false}}
$('glow').oninput=()=>{wanted=Number($('glow').value);$('level').textContent=wanted+'%';setGlow()};
</script></body></html>
)PORTAL";

void showPortal() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", PAGE);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // D1 Mini LED is active-low.
  analogWriteRange(1023);
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(portalIP, portalIP, IPAddress(255, 255, 255, 0));
  if (!WiFi.softAP(AP_NAME, AP_PASSWORD, 6, false, 4)) {
    Serial.println("AP startup failed. Check the password length.");
    return;
  }
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", portalIP);

  server.on("/", HTTP_GET, showPortal);
  server.on("/api/led", HTTP_POST, []() {
    server.sendHeader("Cache-Control", "no-store");
    String raw = server.arg("value");
    if (raw.length() == 0 || raw.length() > 3) {
      server.send(400, "text/plain", "Expected value 0 through 100");
      return;
    }
    for (unsigned int i = 0; i < raw.length(); ++i) {
      if (raw[i] < '0' || raw[i] > '9') {
        server.send(400, "text/plain", "Invalid value");
        return;
      }
    }
    int value = raw.toInt();
    if (value > 100) {
      server.send(400, "text/plain", "Value must be at most 100");
      return;
    }
    analogWrite(LED_BUILTIN, 1023 - (value * 1023 / 100));
    server.send(200, "application/json", "{\"ok\":true}");
  });
  // Android, Apple and Windows connectivity probes receive the portal.
  // Returning a page instead of their expected success response signals captivity.
  server.onNotFound(showPortal);
  server.begin();
  Serial.println();
  Serial.print("Join Wi-Fi: ");
  Serial.println(AP_NAME);
  Serial.println("Portal: http://192.168.4.1");
}

void loop() {
  dns.processNextRequest();
  server.handleClient();
  yield();
}
