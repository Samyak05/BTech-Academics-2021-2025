import java.util.*;

class rectangle
{
	static int l,b,area;
	static void input()
	{	
		Scanner scan=new Scanner(System.in);
		System.out.println("Enter Length");
		l=scan.nextInt();

		System.out.println("Enter Breadth");
		b=scan.nextInt();
	}

	static void area()
	{
		area=l*b;
	}
	
	public static void main(String args[])
	{
		input();
		area();
		System.out.println("Area of rectangle = " +area);
	}
}
