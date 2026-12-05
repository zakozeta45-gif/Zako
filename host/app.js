(function(){
const UPSTREAM="https://webkitty.arabpixel.net/";
const RELEASES="https://api.github.com/repos/zakozeta45-gif/Zako/releases/latest";
let language="ar";
const $=id=>document.getElementById(id);
function setStatus(ar,en){$("status").textContent=language==="ar"?ar:en;}
function renderLanguage(){document.documentElement.lang=language;document.documentElement.dir=language==="ar"?"rtl":"ltr";document.querySelectorAll("[data-ar]").forEach(el=>el.textContent=el.getAttribute("data-"+language));$("lang").textContent=language==="ar"?"EN":"عربي";}
$("lang").addEventListener("click",()=>{language=language==="ar"?"en":"ar";renderLanguage();});
function connection(){const online=navigator.onLine;$("connection").textContent=(online?"● ":"● ")+(language==="ar"?(online?"متصل بالإنترنت":"غير متصل"):(online?"Online":"Offline"));$("connection").style.color=online?"#9bd8a5":"#ff9b83";if(!online)setStatus("الواجهة متاحة إذا كانت مخزنة، لكن الهوست الأصلي يحتاج اتصالاً بالإنترنت.","The cached interface may load, but the upstream host requires an internet connection.");}
$("start").addEventListener("click",()=>{if(!navigator.onLine){setStatus("لا يوجد اتصال. لا يمكن تحميل محرك الجلبريك من الهوست الأصلي.","Offline: the upstream jailbreak engine cannot be reached.");return;}window.location.assign(UPSTREAM);});
window.addEventListener("online",connection);window.addEventListener("offline",connection);
if("serviceWorker" in navigator){window.addEventListener("load",()=>{navigator.serviceWorker.register("./sw.js").then(()=>{$("cache").textContent=language==="ar"?"● التخزين المحلي مفعّل":"● Offline shell enabled";}).catch(()=>{$("cache").textContent=language==="ar"?"● التخزين غير مدعوم":"● Offline cache unavailable";});});}else{$("cache").textContent="● Service Worker unavailable";}
connection();
fetch(RELEASES,{headers:{Accept:"application/vnd.github+json"}}).then(r=>r.ok?r.json():null).then(d=>{if(d&&d.html_url){const a=document.createElement("a");a.href=d.html_url;a.target="_blank";a.rel="noopener";a.textContent=language==="ar"?"تحديث جديد متاح":"New release available";$("cache").appendChild(document.createTextNode(" · "));$("cache").appendChild(a);}}).catch(()=>{});
renderLanguage();
})();