# 毛日子 Paw & Day — 期末作品（Windows EXE）

這是一個虛構的寵物用品購物 APP，提供商品瀏覽、搜尋、分類、收藏、購物車、模擬結帳與本機訂單紀錄。沒有真實付款、收費或寄送。

## 在 Windows 執行

1. 使用 Windows 10 或 Windows 11 的 64 位元 PC，並確認已安裝 Microsoft Edge（或 Google Chrome）。
2. 下載成品 `PawDayShop-v2.exe`，不需要 Android Studio、Unity 或額外伺服器。
3. 雙擊 EXE 啟動；程式會建立僅供本機使用的獨立 APP 視窗。資料保存在本機的專用瀏覽器設定檔。
4. 使用「返回上一頁」切換前一頁，使用「離開 APP」並確認即可關閉。
5. 若無法啟動，請記下錯誤訊息與 Windows 版本。程式未做 Windows 程式碼簽章，若安全軟體阻擋，請先確認來源與系統安全要求，不要關閉防毒或安全功能。

## 原始碼

- `index.html`：完整介面、CSS、商品圖片及 JavaScript 功能。
- `launcher.c`：Windows 本機 HTTP 服務與獨立桌面視窗啟動器。使用系統上的 Edge／Chrome APP 模式；僅監聽 127.0.0.1:47839，沒有對外部署，也不會傳送購物資料。
- `build.py`：用 Linux 的 GCC、GNU binutils 與 Python 3 建置 Windows x64 PE 執行檔。無需下載第三方套件。
- `test-ui.js`：不依賴外部套件的 Node.js 核心功能測試（模擬 DOM，非瀏覽器實機測試）。

建置（Linux x86-64，需 gcc、ld、objcopy、objdump、nm、Python 3）：

```sh
python3 build.py PawDayShop-v2.exe
node test-ui.js
```

## 操作錄影順序

1. 由 Windows 桌面／檔案總管雙擊 EXE，展示啟動。
2. 瀏覽商店、分類與商品搜尋。
3. 點進商品詳情，加入收藏與購物車。
4. 開啟收藏頁，操作返回上一頁。
5. 在購物車增減數量，模擬結帳並確認訂單。
6. 查看訂單紀錄。
7. 點「離開 APP」並確認，展示視窗關閉。

## 驗證狀態

已建置成 Windows x64 GUI PE 格式，並以 Node.js 模擬 DOM 驗證核心商品、搜尋、分類、收藏、頁面返回、購物車、結帳、本機儲存及離開請求。尚未在 Windows 實機執行或驗證實際視窗與退出效果，繳交前請務必測試。

## 版本 2 更新
將原本六格 PNG 商品圖改為六個較小的 JPEG 內嵌檔案，直接用 img 元素顯示。若圖檔載入失敗，會保留商品圖示。
