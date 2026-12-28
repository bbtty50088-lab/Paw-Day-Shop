// State and navigation regression tests using a minimal DOM adapter.
// Run: node test-ui.js (does not claim a real browser or Windows test).
const fs=require('fs'),vm=require('vm'),assert=require('assert');
const html=fs.readFileSync(__dirname+'/index.html','utf8');
const script=html.match(/<script>([\s\S]*?)<\/script>/)[1];
const nodes=new Map(), storage=new Map();
function element(id){
 if(!nodes.has(id))nodes.set(id,{id,innerHTML:'',textContent:'',value:'',disabled:false,open:false,classList:{toggle(){},add(){},remove(){}},addEventListener(){},setAttribute(){},removeAttribute(){},showModal(){this.open=true},close(){this.open=false}});
 return nodes.get(id);
}
const eventHandlers={};
const ctx={assert,console,Intl,Date,setTimeout:()=>0,clearTimeout(){},document:{getElementById:element,querySelectorAll:()=>[],addEventListener:(event,fn)=>{(eventHandlers[event]??=[]).push(fn)}},localStorage:{getItem:k=>storage.get(k),setItem:(k,v)=>storage.set(k,v)},window:{scrollTo(){}},location:{hostname:'127.0.0.1',port:'47839'},fetch:async (url,options)=>{assert.equal(url,'/__exit');assert.equal(options.method,'POST');assert.equal(options.headers['X-Paw-Day-Exit'],'1');return {ok:true}}};
vm.createContext(ctx);
vm.runInContext(script+`
assert.equal(products.length,6);
assert.equal(page,'shop');
assert.equal($('appBack').disabled,true);
query='田野';renderProducts();assert($('productGrid').innerHTML.includes('田野小犬糧'));assert(!$('productGrid').innerHTML.includes('喵喵肉泥罐'));
query='';category='玩具';renderProducts();assert($('productGrid').innerHTML.includes('森系繩結玩具'));assert(!$('productGrid').innerHTML.includes('田野小犬糧'));
category='全部';renderProducts();
productDetail('p0');assert($('dialog').open);$('dialog').close();
toggleFavorite('p0');assert(state.favorites.includes('p0'));
navigate('favorites');assert.equal(page,'favorites');assert($('main').innerHTML.includes('田野小犬糧'));backPage();assert.equal(page,'shop');
add('p0');changeQty('p0',1);assert.equal(count(),2);assert.equal(total(),1360);
navigate('cart');checkout();assert($('dialog').open);confirmOrder();assert.equal(count(),0);assert.equal(page,'orders');assert.equal(state.orders.length,1);assert.equal(state.orders[0].items[0].qty,2);
assert(JSON.parse(localStorage.getItem(KEY)).orders.length===1);$('dialog').close();
backPage();assert.equal(page,'cart');
console.log('PASS: products, search, category, detail, favorite, cart, navigation, checkout, local persistence');
`,ctx);
(async()=>{for(const f of eventHandlers.click)await f({target:{closest:s=>s==='#confirmExit'?{}:null}});console.log('PASS: exit request route and method');})().catch(e=>{console.error(e);process.exitCode=1});
