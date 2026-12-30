import tkinter as tk
from tkinter import messagebox
import os
import random
import logic
import file_handler

class QuizApp:
    def __init__(self, root):
        self.root = root
        self.root.title("مسابقة زويل الممتعة - فريق 5")
        self.root.geometry("500x600")
        self.root.configure(bg="#f5f6fa")
        
        self.name = ""
        self.questions = []
        self.current_q_idx = 0
        self.score = 0
        
        self.show_login_screen()

    def show_login_screen(self):
        self.clear_screen()
        tk.Label(self.root, text="أهلاً بك في مسابقة زويل", font=("Tajawal", 18, "bold"), bg="#f5f6fa", fg="#2f3640").pack(pady=40)
        tk.Label(self.root, text="ادخل اسمك يا بطل:", font=("Tajawal", 12), bg="#f5f6fa").pack(pady=10)
        
        self.name_entry = tk.Entry(self.root, font=("Arial", 14), justify="center", bd=2, relief="flat")
        self.name_entry.pack(pady=10, ipady=5)
        
        tk.Button(self.root, text="ابدأ التحدي", command=self.start_game, bg="#4cd137", fg="white", font=("Tajawal", 12, "bold"), width=15).pack(pady=30)

    def start_game(self):
        name = self.name_entry.get()
        if logic.check_name(name):
            self.name = name
            self.show_difficulty_screen()
        else:
            messagebox.showwarning("تنبيه", "يا ريت تكتب اسمك الأول!")

    def show_difficulty_screen(self):
        self.clear_screen()
        tk.Label(self.root, text="اختار مستوى الصعوبة", font=("Tajawal", 16, "bold"), bg="#f5f6fa").pack(pady=30)
        
        levels = [("سهل ", "easy.txt"), ("متوسط ", "medium.txt"), ("صعب ", "hard.txt")]
        for text, file in levels:
            tk.Button(self.root, text=text, command=lambda f=file: self.load_quiz(f), 
                      font=("Tajawal", 12), width=20, bg="white", bd=1).pack(pady=10)

    def load_quiz(self, filename):
        self.questions = file_handler.load_data(filename)
        if not self.questions:
            messagebox.showerror("خطأ", "مش قادر ألاقي ملف الأسئلة!")
            return
        
        random.shuffle(self.questions)
        self.current_q_idx = 0
        self.score = 0
        self.show_question()

    def show_question(self):
        self.clear_screen()
        if self.current_q_idx < len(self.questions):
            q_text, self.correct_ans = self.questions[self.current_q_idx]
            
            tk.Label(self.root, text=f"سؤال {self.current_q_idx + 1} من {len(self.questions)}", font=("Arial", 10), bg="#f5f6fa").pack(pady=10)
            tk.Label(self.root, text=q_text, font=("Tajawal", 14, "bold"), wraplength=400, bg="#f5f6fa").pack(pady=30)
            
            self.ans_entry = tk.Entry(self.root, font=("Arial", 14), justify="center")
            self.ans_entry.pack(pady=10, ipady=5)
            self.ans_entry.bind('<Return>', lambda e: self.check_answer())
            
            tk.Button(self.root, text="تأكيد الإجابة", command=self.check_answer, bg="#0097e6", fg="white", font=("Tajawal", 11, "bold")).pack(pady=20)
            
            tk.Button(self.root, text=" تلميح", command=self.get_hint, bg="#f1c40f", font=("Arial", 9)).pack()
        else:
            self.show_final_result()

    def get_hint(self):
        hint = logic.get_first_hint(self.correct_ans)
        messagebox.showinfo("تلميح", f"أول حرف هو: {hint}")

    def check_answer(self):
        user_ans = self.ans_entry.get()
        if logic.compare_ans(user_ans, self.correct_ans):
            self.score += 1
            messagebox.showinfo("صح", "إجابة ممتازة!")
        else:
            messagebox.showerror("خطأ", f"{logic.get_performance_msg(0, 100)}\nالصح هو: {self.correct_ans}")
        
        self.current_q_idx += 1
        self.show_question()

    def show_final_result(self):
        self.clear_screen()
        grade = logic.get_grade_status(self.score, len(self.questions))
        msg = logic.get_performance_msg(self.score, len(self.questions))
        
        tk.Label(self.root, text="تمت المسابقة بنجاح!", font=("Tajawal", 18, "bold"), bg="#f5f6fa").pack(pady=30)
        tk.Label(self.root, text=f"درجتك: {self.score} من {len(self.questions)}", font=("Arial", 14), bg="#f5f6fa").pack(pady=10)
        tk.Label(self.root, text=f"التقدير: {grade}", font=("Tajawal", 14, "bold"), fg="#e67e22", bg="#f5f6fa").pack(pady=5)
        tk.Label(self.root, text=msg, font=("Tajawal", 11), bg="#f5f6fa").pack(pady=20)
        
        file_handler.save_and_print_result(self.name, self.score, len(self.questions), grade)
        
        tk.Button(self.root, text="العودة للرئيسية", command=self.show_login_screen, bg="#7f8c8d", fg="white").pack(pady=20)

    def clear_screen(self):
        for widget in self.root.winfo_children():
            widget.destroy()

if __name__ == "__main__":
    root = tk.Tk()
    app = QuizApp(root)
    root.mainloop()