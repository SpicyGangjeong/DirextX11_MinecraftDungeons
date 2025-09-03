# dungeons BlockID -> java BlockName 변환 스크립트
from BlockBitMap import blocks

# 던전스 BlockID 기준으로 검색하기 쉽게 dict 생성
dungeons_to_java = {}
for entry in blocks:
    dungeon_vals = entry['dungeons']
    java_vals = entry['java']

    # 첫 번째 값(0x0003 같은 것만)을 기준으로 매핑
    block_id = dungeon_vals[0]
    if block_id not in dungeons_to_java:
        dungeons_to_java[block_id] = []
    dungeons_to_java[block_id].append(java_vals[0])  # java의 첫번째 인자만 저장

# 반복 입력 루프
print("던전스 BlockID(10진수)를 입력하면 대응되는 Java 블록 이름을 출력합니다. (종료하려면 q)")
while True:
    user_input = input("던전스 BlockID 입력: ")
    if user_input.lower() in ("q", "quit", "exit"):
        break
    try:
        num = int(user_input)
        if num in dungeons_to_java:
            print("가능한 Java 블록들:", dungeons_to_java[num])
        else:
            print("해당 ID는 매핑에 없음.")
    except ValueError:
        print("숫자를 입력하거나 q로 종료하세요.")
