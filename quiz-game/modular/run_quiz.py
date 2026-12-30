import logic
import file_handler
import random

def start_from_terminal():
    print("\n--- نظام المسابقة عبر Terminal (فريق 5) ---")
    name = input("ادخل اسمك: ")

    print("1. سهل | 2. متوسط | 3. صعب")
    choice = input("اختار المستوى (1/2/3): ")
    files = {'1': 'easy.txt', '2': 'medium.txt', '3': 'hard.txt'}
    filename = files.get(choice, 'easy.txt')

    questions = file_handler.load_data(filename)
    if not questions:
        print("خطأ في تحميل الأسئلة!")
        return

    score = 0
    random.shuffle(questions)

    for q, a in questions:
        print(f"\nسؤال: {q}")
        ans = input("إجابتك: ")
        
        if logic.compare_ans(ans, a):
            score += 1
            print("صح!")
        else:
            print(f"غلط! الصح هو: {a}")

    grade = logic.get_grade_status(score, len(questions))
    
    file_handler.save_and_print_result(name, score, len(questions), grade)

if __name__ == "__main__":
    start_from_terminal()