#include <stdio.h>
#define SIZE 4
int main(void)
{
    int value1 = 44;
    int arr[SIZE];
    int value2 = 88;
    int i;
    printf("value1=%d,value2=%d\n", value1, value2);
    for (i = -1; i <= SIZE; i++)
        arr[i] = 2 * i + 1;
    for (i = -1; i < 7; i++)
        printf("%2d %d\n", i, arr[i]);

    /*   arr[-1]과 arr[4]는 배열의 경계를 벗어난 접근이므로 정의되지 않은 동작(Undefined Behavior)을 초래할 수 있음.
    그러나 이 예제에서는 value1과 value2의 값을 덮어쓰게 되어 출력 결과에 영향을 미침.
    일반적으로 배열의 경계를 벗어난 접근은 피해야 함. */

    /* => C에서의 스택 메모리는 아래 방향으로 쌓임.
        즉, 변수 선언 순서가 다음과 같다고 하면:
        [value2]
        [value1]
        [arr[3]]
        [arr[2]]
        [arr[1]]
        [arr[0]]
        arr[-1]은 arr보다 위쪽, 즉 value1 부분을 침범.
        arr[4]는 arr보다 아래쪽, 즉 value2 부분을 침범.
        결과적으로, 프로그램이 arr[-1]이나 arr[4]를 건드리면 value1, value2의 메모리를 overwrite하게 됨.
    */
    printf("value1=%d, value2=%d\n", value1, value2);
    printf("arr[-1]의 주소: %p\n", &arr[-1]);
    printf("arr[4]의 주소: %p\n", &arr[4]);
    printf("value1의 주소: %p\n", &value1);
    printf("value2의 주소: %p\n", &value2);
    /* arr[-1]과 value1의 주소가 같고,
       arr[4]와 value2의 주소가 같아야 논리가 완성되지만
       시스템/컴파일러 최적화 방식에 따라 달라질 수 있다는 걸 확인 가능함.

       macOS ARM64+Clang 환경에서는 스택 메모리가 위에서 아래로 자라기 때문에 실제 메모리 배치는 아래와 같이 진행됨.
       (높은 주소)
        [ value2 ]
        [ arr[3] ]
        [ arr[2] ]
        [ arr[1] ]
        [ arr[0] ]
        [ value1 ]
        (낮은 주소)
        이는 컴파일러가 int 배열과 단일 변수의 정렬을 다르게 적용했기 때문.
        => 따라서 컴파일러/플랫폼에 따라 다르게 나타날 수 있음.

        요약: arr[-1]이 value1과 같은 주소를 참조하는 건 "VS 컴파일 구조에서 우연히 그렇게 된 것"이며, C 표준에서 허용된 일이 아님.
        "결과적으로 그렇게 보이는 것일 뿐",
        C 표준에서는 전혀 보장되지 않은 동작임.
    */
    return 0;
}
