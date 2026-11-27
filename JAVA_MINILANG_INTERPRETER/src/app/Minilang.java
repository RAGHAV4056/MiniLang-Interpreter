package app;
import java.util.Scanner;
import core.Interpreter;
public class Minilang
	{public static void main(String args[])
    	{Interpreter interpreter = new Interpreter();
         Scanner sc = new Scanner(System.in);
         System.out.println("  ====================================");
         System.out.println("       MINI LANGUAGE INTERPRETER");
         System.out.println("  ====================================");
         System.out.println("Write Below what Command You want to give :-");
         while(true)
         	{System.out.print("--> ");
             String line = sc.nextLine();
             if(line.equals("exit") || line.equals("exit interpreter"))
                {break;}
             interpreter.parse(line);
             interpreter.executeCommands();}
         System.out.println("\n====================================================");
         System.out.println(" Thank you for using MiniLang Interpreter");
         System.out.println(" Version : 2.0.0");
         System.out.println(" Interpreter Closed Successfully");
         System.out.println("====================================================");
         sc.close();}}