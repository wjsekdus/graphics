#include <GL/glut.h>
#include <string>
#include "mesh.h"

float earth = 0.0f;//지구
float moon = 0.0f;//달
float ship = 0.0f;//우주선
CMesh g_mesh;//외부 obj 저장
//달토끼
float p[3] = { 0, 0.5, 0 };//시작위치
float v[3] = { 0, 0, 0 };
float a[3] = { 0, -3, 0 };//x, y, z

int cameraMode = 1;//카메라 모드

void MyTimer(int notUsed) {
	earth += 1.0f;
	moon += 2.0f;
	ship += 1.5f;

	if (earth > 360) earth -= 360;
	if (moon > 360) moon -= 360;
	if (ship > 360) ship -= 360;
	
	//달토끼 물리엔진(중력)
	float time = 0.02;
	for (int i = 0; i < 3; i++)
		v[i] = v[i] + a[i] * time;//속도
	for (int i = 0; i < 3; i++)
		p[i] = p[i] + v[i] * time;//위치

	if (p[1] < 0.0) {//충돌
		v[1] = fabs(v[1]);
		p[1] = 0.0;
	}
	glutTimerFunc(10, MyTimer, 0);
	glutPostRedisplay();
}

void MyDisplay() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(-3.0, 3.0, -3.0, 3.0, -10.0, 50.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	//카메라
	if (cameraMode == 1)//태양계 전체
	{
		gluLookAt(20, 20, 20,
			0, 0, 0,
			0, 1, 0);
	}
	else if (cameraMode == 2)//y = 0
	{
		gluLookAt(20, 0, 5,
			0, 0, 0,
			0, 1, 0);
	}
	else if (cameraMode == 3)//우주선 1인칭 카메라 시점
	{
		float x = sin((ship) * 3.141592f / 180.0f) * 4.0f;
		float z = cos((ship) * 3.141592f / 180.0f) * 4.0f;
	
		float dx = sin((ship + 45.0f) * 3.141592f / 180.0f);
		float dz = cos((ship + 45.0f) * 3.141592f / 180.0f);

		gluLookAt(
			x, 0, z,
			x + dx, 0, z + dz,
			0, 1, 0
		);
	}

	GLfloat gold[4] = { 0.75f, 0.65f, 0.45f, 1.0f }; //색
	GLfloat blue[4] = { 0.35f, 0.45f, 0.85f, 1.0f };
	GLfloat red[4] = { 1.0f,0.0f,0.0f,1.0f };
	GLfloat gray[] = { 0.7f,0.7f,0.7f,1.0f };

	//태양(glut)
	glPushMatrix();
		glMaterialfv(GL_FRONT, GL_DIFFUSE, red);//색 적용
		glutSolidSphere(0.5, 10, 10);

		//지구(glut)
		glPushMatrix();
			glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, blue);
			glRotatef(earth, 0, 1, 0);
			glTranslatef(2, 0, 0);
			glutWireSphere(0.3, 10, 10);

			//달(glut)
			glPushMatrix();
				glRotatef(moon, 0, 1, 0);
				glTranslatef(1, 0, 0);
				glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, gray);
				glutWireSphere(0.1, 10, 10);

				//달토끼(외부 obj파일)
				glPushMatrix();
					glMaterialfv(GL_FRONT, GL_DIFFUSE, gold);
					glScalef(g_mesh._scale, g_mesh._scale, g_mesh._scale);
					glScalef(0.1, 0.1, 0.1);
					Vec3 center = g_mesh._center;
					glTranslatef(-center.x, -center.y, -center.z);
					glTranslatef(0, 0.2, 0);
					glTranslatef(p[0], p[1], p[2]);
					g_mesh.DrawMesh();
				glPopMatrix();
			glPopMatrix();
		glPopMatrix();

		//우주선(glVertex)
		glPushMatrix();
			glRotatef(ship, 0, 1, 0);
			glTranslatef(4, 0, 0);
			glRotatef(270, 1, 0, 0);
			glScalef(0.25, 0.25, 0.25);
			//몸통(사각형)
			glMaterialfv(GL_FRONT, GL_DIFFUSE, gold);
			glBegin(GL_QUADS);
				// 앞면
				glNormal3f(0, 0, 1);
				glVertex3f(-0.25f, -0.5f, 0.25f);
				glVertex3f(0.25f, -0.5f, 0.25f);
				glVertex3f(0.25f, 0.25f, 0.25f);
				glVertex3f(-0.25f, 0.25f, 0.25f);
				// 오른쪽
				glNormal3f(1, 0, 0);
				glVertex3f(0.25f, -0.5f, 0.25f);
				glVertex3f(0.25f, -0.5f, -0.25f);
				glVertex3f(0.25f, 0.25f, -0.25f);
				glVertex3f(0.25f, 0.25f, 0.25f);
				// 뒤
				glNormal3f(0, 0, -1);
				glVertex3f(0.25f, -0.5f, -0.25f);
				glVertex3f(-0.25f, -0.5f, -0.25f);
				glVertex3f(-0.25f, 0.25f, -0.25f);
				glVertex3f(0.25f, 0.25f, -0.25f);
				// 왼쪽
				glNormal3f(-1, 0, 0);
				glVertex3f(-0.25f, -0.5f, -0.25f);
				glVertex3f(-0.25f, -0.5f, 0.25f);
				glVertex3f(-0.25f, 0.25f, 0.25f);
				glVertex3f(-0.25f, 0.25f, -0.25f);
				// 바닥
				glNormal3f(0, -1, 0);
				glVertex3f(-0.25f, -0.5f, -0.25f);
				glVertex3f(0.25f, -0.5f, -0.25f);
				glVertex3f(0.25f, -0.5f, 0.25f);
				glVertex3f(-0.25f, -0.5f, 0.25f);
			glEnd();
			//지붕
			glMaterialfv(GL_FRONT, GL_DIFFUSE, red);
			glBegin(GL_TRIANGLES);
				// 앞면
				glNormal3f(0, 0.7f, 0.7f);
				glVertex3f(0.0f, 0.7f, 0.0f);
				glVertex3f(-0.25f, 0.25f, 0.25f);
				glVertex3f(0.25f, 0.25f, 0.25f);
				// 오른쪽
				glNormal3f(0.7f, 0.7f, 0);
				glVertex3f(0.0f, 0.7f, 0.0f);
				glVertex3f(0.25f, 0.25f, 0.25f);
				glVertex3f(0.25f, 0.25f, -0.25f);
				// 뒤
				glNormal3f(0, 0.7f, -0.7f);
				glVertex3f(0.0f, 0.7f, 0.0f);
				glVertex3f(0.25f, 0.25f, -0.25f);
				glVertex3f(-0.25f, 0.25f, -0.25f);
				// 왼쪽
				glNormal3f(-0.7f, 0.7f, 0);
				glVertex3f(0.0f, 0.7f, 0.0f);
				glVertex3f(-0.25f, 0.25f, -0.25f);
				glVertex3f(-0.25f, 0.25f, 0.25f);
			glEnd();
		glPopMatrix();
	glPopMatrix();

	glutSwapBuffers();
}
// 키보드
void MyKeyboard(unsigned char key, int x, int y) {
	switch (key) {
	case '1':
		cameraMode = 1;
		break;
	case '2':
		cameraMode = 2;
		break;
	case '3':
		cameraMode = 3;
		break;
	default:
		break;
	}
}
// 조명
static void InitGL()
{
	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);
	//glCullFace(GL_BACK);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_NORMALIZE);
	glShadeModel(GL_SMOOTH); //셰이딩

	GLfloat lightPos[4] = { 2.0f, 3.0f, 4.0f, 1.0f };
	GLfloat lightDif[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	GLfloat lightAmb[4] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDif);
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);

	GLfloat matDif[4] = { 0.75f, 0.65f, 0.45f, 1.0f };
	GLfloat matSpc[4] = { 0.3f,  0.3f,  0.3f,  1.0f };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, matDif);
	glMaterialfv(GL_FRONT, GL_SPECULAR, matSpc);
	glMaterialf(GL_FRONT, GL_SHININESS, 32.0f);

	glClearColor(0.12f, 0.12f, 0.14f, 1.0f);
}

void Init() {
	InitGL();//조명 등
	g_mesh.LoadOBJ("stanford-bunny.obj");//obj파일 읽기
}

int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowSize(800, 800);
	glutInitWindowPosition(0, 0);
	glutCreateWindow("OpenGL Sample Drawing");

	Init();

	glutDisplayFunc(MyDisplay);
	glutKeyboardFunc(MyKeyboard);
	glutTimerFunc(0, MyTimer, 0);

	glutMainLoop();
	return 0;
}
