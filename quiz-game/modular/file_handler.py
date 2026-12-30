import os

def load_data(filename):
    questions = []
    if os.path.exists(filename):
        with open(filename, 'r', encoding='utf-8') as f:
            for line in f:
                if ',' in line:
                    questions.append(line.strip().split(','))
    return questions

def save_and_print_result(name, score, total, grade):
    output_text = f"الطالب: {name} | الدرجة: {score}/{total} | التقدير: {grade}"
    
    print("\n" + "="*40)
    print("تم تسجيل نتيجة جديدة:")
    print(output_text)
    print("="*40 + "\n")
    
    with open('final_report.txt', 'a', encoding='utf-8') as f:
        f.write(output_text + "\n")