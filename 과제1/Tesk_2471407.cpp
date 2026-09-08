//로봇이 조종하는 놀이공원
//방향키(왼, 오)-관람차 회전 방향 조절
//스페이스 키-밤낮 바꾸기
#include <GL/glut.h>
#include <stdlib.h>
#include <math.h>

float t = 0; //관람차 회전 각도
int d = 0; //관람차 방향
bool light = false; //관람차 빛

float fx[10], fy[10];
float ft[10];   // 퍼지는 정도 (시간)
bool active[10];

int fireTimer = 0;
int currentTime = 0;

void MyTimer(int v) {//관람차 회전시키기
	if (d == 0) {
		t = t - 0.3f;//시계방향
	}
	else {
		t = t + 0.3f;//반시계방향
	}
	if (light) {
		currentTime++;
		if (currentTime > fireTimer) {
			currentTime = 0;
			for (int i = 0; i < 10; i++) {
				if (!active[i]) {
					fx[i] = (rand() / (float)RAND_MAX) * 2.0f - 1.0f;
					fy[i] = (rand() / (float)RAND_MAX) * 2.0f - 1.0f;
					ft[i] = 0;
					active[i] = true;
					break;
				}
			}
			fireTimer = rand() % 500;
		}
	}
	glutTimerFunc(10, MyTimer, 0);
	glutPostRedisplay();
}
void MySpecial(int key, int x, int y) {//관람차 방향 바꾸기
	switch (key) {
	case GLUT_KEY_LEFT:  d = 1; break;
	case GLUT_KEY_RIGHT: d = 0; break;
	}
	glutPostRedisplay();
}
void MyKeyboard(unsigned char key, int x, int y) {//관람차 불 켜기(색 바꾸기)
	if (key == ' ') {
		light = !light;
	}
	glutPostRedisplay();
}
void MyDisplay() {
	if (light) {
		glClearColor(0.0, 0.0, 0.0, 0.0);
	}
	else{ 
		glClearColor(1.0, 1.0, 1.0, 1.0); 
	}
	glClear(GL_COLOR_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);

	//키 안내-방향기
	glPushMatrix();
		glColor3f(0, 0, 0);
		glScalef(1, 1, 0.01);
		glPushMatrix();//위
			glTranslatef(0.6, -1, 0);
			glutWireCube(0.2);
		glPopMatrix();
		glPushMatrix();//아래
			glTranslatef(0.6, -1.2, 0);
			glutWireCube(0.2);
		glPopMatrix();
		glColor3f(0, 1, 1);
		glPushMatrix();//왼
			glTranslatef(0.4, -1.2, 0);
			glutWireCube(0.2);
		glPopMatrix();
		glPushMatrix();//오
			glTranslatef(0.8, -1.2, 0);
			glutWireCube(0.2);
		glPopMatrix();
	glPopMatrix();
	//키 안내-스페이스키
	glPushMatrix();
		glScalef(1, 0.2, 0.01);
		glTranslatef(-0.6, -6, 0);
		glutWireCube(1);
	glPopMatrix();

	//불꽃놀이(Lv1)
	glColor3f(1, 0, 1);
	for (int i = 0; i < 10; i++) {
		if (active[i]) {
			ft[i] += 0.02f;
			for (int j = 0; j < 10; j++) {
				float rad = (360.0f / 10 * j) * (3.14159 / 180);
				glPushMatrix();
				glTranslatef(fx[i] + cos(rad) * ft[i], fy[i] + sin(rad) * ft[i], -8);
				glutWireSphere(0.05, 4, 4);
				glPopMatrix();
			}
			if (ft[i] > 2.0f) {
				active[i] = false;
			}
		}
	}
	//기계 팔-오른쪽(Lv1)
	glPushMatrix();
		glColor3f(0.0, 0.0, 1.0);
		glTranslatef(0.65, -0.7, 1.8);
		glTranslatef(0, 0, -1.5);
		if (d == 0) {
			glRotatef(-15, 0, 0, 1);
		}
		else{
			glRotatef(15, 0, 0, 1);
			glTranslatef(-0.07, 0, 0);
		}
		glTranslatef(0, 0, 1.5);
		glRotatef(-90, 0, 0, 1);
		glScalef(0.15, 0.15, 1.5);
		glutWireCube(2);
		//기계 손(Lv2)
		glPushMatrix();
			glTranslatef(0, 0, -1.1);
			glScalef(1, 1, 0.1);
			glutWireCube(2);
			//기계 손가락-엄지(Lv3)
			glPushMatrix();
				glTranslatef(-1.3, 0.1, 0);
				glScalef(0.35, 0.2, 0.2);
				glutWireCube(2);
				//엄지 관절(Lv4)
				glPushMatrix();
					glTranslatef(-1.3, 0, 0);
					glutWireSphere(1, 5, 5);
					//엄지 끝마디(Lv5)
					glPushMatrix();
						glTranslatef(-1, -0.8, 0);
						glRotatef(45, 0, 0, 1);
						glutWireCube(2);
					glPopMatrix();
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-검지(Lv3)
			glPushMatrix();
				glTranslatef(-0.7, 0, -1.3);
				glScalef(0.2, 0.2, 0.35);
				glutWireCube(2);
				//검지 끝마디(Lv4)
				glPushMatrix();
					glScalef(1, 0.35/0.2, 0.2/0.35);
					glTranslatef(0, -1, -2.5);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-중지(Lv3)
			glPushMatrix();
				glTranslatef(-0.2, 0, -1.45);
				glScalef(0.2, 0.2, 0.5);
				glutWireCube(2);
				//중지 끝마디(Lv4)
				glPushMatrix();
					glScalef(1, 0.5 / 0.2, 0.2 / 0.5);
					glTranslatef(0, -1, -2);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-약지(Lv3)
			glPushMatrix();
				glTranslatef(0.3, 0, -1.3);
				glScalef(0.2, 0.2, 0.35);
				glutWireCube(2);
				//약지 끝마디(Lv4)
				glPushMatrix();
					glScalef(1, 0.35/0.2, 0.2/0.35);
					glTranslatef(0, -1, -1.9);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-소지(Lv3)
			glPushMatrix();
				glTranslatef(0.8, 0, -1.2);
				glScalef(0.2, 0.2, 0.25);
				glutWireCube(2);
				//소지 끝마디(Lv4)
				glPushMatrix();
					glScalef(1, 0.25/0.2, 0.2/0.25);
					glTranslatef(0, -1, -1.8);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
		glPopMatrix();
	glPopMatrix();

	//조종 장치(Lv1)
	glPushMatrix();
		glColor3f(1.0, 0.0, 0.0);
		glTranslatef(0, -1.5, 1);
		glutWireCube(2);
		//방향 조절 막대기(Lv2)
		glPushMatrix();
			glTranslatef(0.5, 1.1, 0);
			glTranslatef(0, -0.15, 0);
			if (d == 0) {
				glRotatef(-15, 0, 0, 1);
			}
			else {
				glRotatef(15, 0, 0, 1);
			}
			glTranslatef(0, 0.15, 0);
			glScalef(0.2, 1, 0.2);
			glutWireCube(0.3);
			//방향 조절 막대기 손잡이(Lv3)
			glPushMatrix();
				glTranslatef(0, 0.13, 0);
				glScalef(5, 1, 5);
				glutWireSphere(0.07, 8, 8);
			glPopMatrix();
		glPopMatrix();
			//빛 버튼(Lv2)
		glPushMatrix();
			glTranslatef(-0.5, 1, 0);
			glScalef(1, 0.2, 1);
			glutWireSphere(0.1, 8, 3);
		glPopMatrix();
	glPopMatrix();

	//기계 팔-왼쪽(Lv1)
	glPushMatrix();
		glColor3f(0,0,1);
		if (light) {
			glTranslatef(0, 0, 0.4);
		}
		glTranslatef(-0.6, -0.7, 1.8);
		glRotatef(180, 0, 0, 1);
		glScalef(0.15, 0.15, 1.5);
		glutWireCube(2);
		//기계 손(Lv2)
		glPushMatrix();
			glTranslatef(0, 0, -1.1);
			glScalef(1, 1, 0.1);
			glutWireCube(2);
			//기계 손가락-엄지(Lv3)
				glPushMatrix();
				glTranslatef(-1.3, 0, 0);
				glScalef(0.35, 0.2, 0.2);
				glutWireCube(2);
				//엄지 끝마디(Lv4)
				glPushMatrix();
					glTranslatef(-1.8, 0, 0);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-검지(Lv3)
			glPushMatrix();
				glTranslatef(-0.7, 0, -1.3);
				glScalef(0.2, 0.2, 0.35);
				glutWireCube(2);
				//검지 끝마디(Lv4)
				glPushMatrix();
					glTranslatef(0, 0, -1.9);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-중지(Lv3)
			glPushMatrix();
				glTranslatef(-0.2, 0, -1.45);
				glScalef(0.2, 0.2, 0.5);
				glutWireCube(2);
				//중지 끝마디(Lv4)
				glPushMatrix();
					glTranslatef(0, 0, -2);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-약지(Lv3)
			glPushMatrix();
				glTranslatef(0.3, 0, -1.3);
				glScalef(0.2, 0.2, 0.35);
				glutWireCube(2);
				//약지 끝마디(Lv4)
				glPushMatrix();
					glTranslatef(0, 0, -1.9);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
			//기계 손가락-소지(Lv3)
			glPushMatrix();
				glTranslatef(0.8, 0, -1.2);
				glScalef(0.2, 0.2, 0.25);
				glutWireCube(2);
				//소지 끝마디(Lv4)
				glPushMatrix();
					glTranslatef(0, 0, -1.8);
					glutWireCube(2);
				glPopMatrix();
			glPopMatrix();
		glPopMatrix();
	glPopMatrix();

	//관람차 지지대(Lv1)
	glPushMatrix();
		glColor3f(0.5, 0.5, 0.5);
		glTranslatef(0, -1.5, -5);
		glRotatef(-90, 1, 0, 0);
		glutWireCone(0.5, 1.5, 10, 10);
		//관람차(Lv2)
		glPushMatrix();
			
			glRotatef(90, 1, 0, 0);
			glTranslatef(0, 1.5, 0);
			glRotatef(t, 0, 0, 1);
			glScalef(1, 1, 0.2);
			glutWireSphere(1, 10, 10);
				//관람칸(Lv3)
				glColor3f(0, 1, 0);
				glScalef(1, 1, 5);
				if (light == true) {
					glColor3f(1.0, 1.0, 0.0);
				}
				for (int i = 0; i < 10; i++) {
					float rad = ((360 / 10) * i) * (3.14159 / 180);
					glPushMatrix();
						glTranslatef(cos(rad), sin(rad), 0);
						glutWireSphere(0.2, 10, 10);
					glPopMatrix();
				}
		glPopMatrix();
	glPopMatrix();
	glFlush();
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGBA);
	glutInitWindowSize(600, 600);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("OpenGL Sample Drawing");
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(20, 1, 0.1, 1000);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	gluLookAt(0, 1.6, 8,
		0, 0, 0,
		0, 1, 0);

	glutDisplayFunc(MyDisplay);
	glutTimerFunc(10, MyTimer, 0);
	glutSpecialFunc(MySpecial);
	glutKeyboardFunc(MyKeyboard);
	glutMainLoop();
	return 0;
}