# Prompts to copy

Replace the dates and facts with your own. On Codex use $travel-recap-skill. In another chat select the skill or mention Travel-Recap-Skill.

## 1 · Timeline

> ใช้ Travel-Recap-Skill อ่าน Timeline.json เฉพาะปี 2027 แยกวันและวิธีเดินทาง ตัวเลขจากไฟล์กับตัวเลขประมาณการต้องแยกกัน แจ้งวันขาดและช่วงซ้ำก่อน ยังไม่ต้องสร้างวิดีโอ

> Review the attached travel history for 2027 in local time. List each leg, mode, distance and source. Flag duplicates, jumps and missing return journeys. Wait for corrections before rendering.

## 2 · Music

> ใช้ไฟล์เพลงที่แนบ ตัดตั้งแต่วินาทีที่ 30 ยาว 45 วินาที วัดจังหวะจากเสียงจริง เลือกช่วงที่บีตชัดให้ตรงกับเที่ยวบินหลัก

> Use the attached music from 00:30 for 45 seconds. Measure the tempo and first beat. Put the longest flight on the musical drop. Report any timing uncertainty.

## 3 · Travel context

> ฉันอยู่สเปน เดินทางด้วยรถไฟจากมาดริดไปบาร์เซโลนา จากนั้นบินไปอิตาลี ขากลับนั่งเรือแล้วต่อรถไฟ ไม่ได้ทำงาน Offshore ตัดเส้นทางใกล้บ้านออก ขอให้ถามเฉพาะจุดที่ยังไม่แน่ใจ

> I live in Japan. The airport visit was a drop-off. I only took the train home. Exclude my commute and mask the first and last kilometre near home. Do not add a flight.

> I rotate between a port and a vessel. Use a boat for crew changes. My return was two days early. Do not add a platform unless I give you a location.

## 4 · Render

> ยืนยันแผนแล้ว สร้างวิดีโอ 9:16 ให้แสดงทีละเส้น เก็บเส้นเก่าไว้ แสดงเดือน พาหนะ และกิโลเมตรสะสม ใช้ข้อความไทย ยาว 50 วินาที พร้อมไฟล์ Lite ตรวจภาพและเสียงก่อนส่ง

> Render the approved plan at 1080×1920, 60 fps. Keep the old routes visible, avoid extra location captions, split Stories at a trip change, and make Lite copies. Save privately.

## 5 · Revise

> คงเส้นทางกับยอดระยะทางเดิม เพิ่มน้ำหนักที่จังหวะกลอง ลดการซูมช่วงร้อง ตรวจจุดเปลี่ยนยานพาหนะ แล้วส่งออกเป็นรุ่นใหม่โดยเก็บไฟล์เดิมไว้

> Keep the route order and total unchanged. Recheck the first downbeat and align the vehicle change at the chorus. Export a separate version. Tell me which timing settings changed.
