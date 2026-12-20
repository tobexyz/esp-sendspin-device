#include "pairing_page.h"

namespace sendspin_device {
namespace pairing_page {

const char kCard[] PROGMEM = R"HTML( <div class="card" id="pairCard"><h2>Pairing</h2>
  <div class="row"><label for="ptoken">Token</label><input id="ptoken" type="text" readonly></div>
  <div class="row"><label></label><button class="b alt" id="pcopy">Copy</button><button class="b alt" id="pnew">New token</button></div>
  <div id="precs"></div>
  <div id="pcode" style="display:none">
   <div class="row"><label for="pcodev">Pairing code</label><input id="pcodev" type="text" readonly><button class="b alt" id="pcnew">New code</button></div>
   <div class="row"><label>Pairing window</label><span id="pwin"></span></div>
  </div>
  <div class="msg" id="pmsg"></div>
  <small>A server that pairs with this device proves who it is, and nobody else can play to it (switch off the unpaired access to require this). Enter the token at the server to pair.
  The token is a secret: whoever has it can pair a server with this device. A new token does not unpair the servers that are paired.
  <span id="pcodehelp" style="display:none"><br>To pair with the code instead, hold the BOOT button for two seconds (the window is open for five minutes; hold again to close it), choose the static code at the server and type the code
  above. Anyone who sees the code can pair while the window is open: keep it to yourself, and do not open the window when you do not pair.</span></small></div>
)HTML";

const char kScript[] PROGMEM = R"HTML(
async function loadPairing(){const r=await jget('/api/pairing');$('ptoken').value=r.token||'';const box=$('precs');box.innerHTML='';(r.records||[]).forEach(x=>{const d=document.createElement('div');d.className='k';d.innerHTML='<span></span><button class="b alt"></button>';d.children[0].textContent=(x.name||'Server')+' ('+x.id.slice(0,8)+')';d.children[1].textContent='Unpair';d.children[1].onclick=async()=>{if(confirm('Remove this pairing?')){await jpost('/api/pairing/remove',{id:x.id});loadPairing()}};box.appendChild(d)});if(!(r.records||[]).length)box.innerHTML='<div class="msg">Not paired with any server.</div>';$('pcode').style.display=$('pcodehelp').style.display=r.codeAvailable?'':'none';$('pcodev').value=r.code||'';$('pwin').textContent=r.window==='open'?'open, '+Math.ceil(r.windowLeft/60)+' min left':r.window==='exhausted'?'open, but used up (five wrong codes): hold BOOT for 2 s to start a new one':'closed (hold the BOOT button for 2 s to open it)'}
$('pcopy').onclick=async()=>{try{await navigator.clipboard.writeText($('ptoken').value);msg('pmsg','Copied','ok')}catch(e){$('ptoken').select();msg('pmsg','Select the text and copy it','')}};
$('pnew').onclick=async()=>{if(confirm('Make a new token? The old one stops working.')){await jpost('/api/pairing/regenerate');loadPairing()}};
$('pcnew').onclick=async()=>{if(confirm('Make a new pairing code? The old one stops working.')){await jpost('/api/pairing/newcode');loadPairing()}};
loadPairing();setInterval(()=>{if(document.getElementById('system').classList.contains('on'))loadPairing()},3000);
)HTML";

}  // namespace pairing_page
}  // namespace sendspin_device
