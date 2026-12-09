// Progressive enhancement: expand only the native details ancestors of a deep link.
export function revealAnchor(doc=document, hash=location.hash){
  let id;
  try { id=decodeURIComponent(hash.slice(1)); } catch { return; }
  if(!id) return;
  const target=doc.getElementById(id);
  if(!target) return;
  let changed=false;
  for(let n=target;n;n=n.parentElement){
    if(n.tagName==='DETAILS'&&!n.open){n.open=true;changed=true;}
  }
  if(changed) requestAnimationFrame(()=>target.scrollIntoView({block:'start'}));
}
window.addEventListener('hashchange',()=>revealAnchor());
// Module scripts execute after document parsing; generated quiz groups are built by btrees.mjs first.
revealAnchor();
