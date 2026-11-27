package core;
import java.util.*;
import model.Variable;
import command.*;
import exception.InterpreterException;
public class Interpreter
	{private TreeMap<String, Variable> variables = new TreeMap<>();
     private Queue<Command> commandQueue = new LinkedList<>();
     ArrayList<String> tokenize(String line)
     	{ArrayList<String> tokens = new ArrayList<>();
         if(line.trim().isEmpty())
            {return tokens;}
         String[] words = line.trim().split("\\s+");
         for(String word : words)
            {tokens.add(word);}
         return tokens;}
    public void parse(String line)
    	{ArrayList<String> tokens = tokenize(line);
         if(tokens.size() == 0)
            {return;}
         String cmd = tokens.get(0);
         if((cmd.equals("store") || cmd.equals("set")) && tokens.size() == 4 && tokens.get(2).equals("as"))
            {commandQueue.add(new StoreCommand(tokens.get(1), tokens.get(3)));}
         else if((cmd.equals("display") || cmd.equals("print")) && tokens.size() == 3)
            {commandQueue.add(new DisplayCommand(tokens.get(2)));}
         else if(cmd.equals("delete") && tokens.size() == 2)
            {commandQueue.add(new DeleteCommand(tokens.get(1)));}
         else if(cmd.equals("update") && tokens.size() == 4 && tokens.get(2).equals("as"))
            {commandQueue.add(new UpdateCommand(tokens.get(1), tokens.get(3)));}
         else if(cmd.equals("increase") && tokens.size() == 4 && tokens.get(2).equals("by"))
         	{try
         		{commandQueue.add(new IncreaseCommand(tokens.get(1),
                  Float.parseFloat(tokens.get(3))));}
             catch(NumberFormatException e)
         		{System.out.println("Error : Invalid Number");}}
         else if(cmd.equals("decrease") && tokens.size() == 4 && tokens.get(2).equals("by"))
         	{try
         		{commandQueue.add(new DecreaseCommand(tokens.get(1), Float.parseFloat(tokens.get(3))));}
             catch(NumberFormatException e)
         		{System.out.println("Error : Invalid Number");}}
         else if(cmd.equals("compare") && tokens.size() == 4 && tokens.get(2).equals("&"))
            {commandQueue.add(new CompareCommand(tokens.get(1), tokens.get(3)));}
        else if(cmd.equals("showvars"))
            {commandQueue.add(new ShowVarsCommand());}
        else if(cmd.equals("countvars"))
            {commandQueue.add(new CountVarsCommand());}
        else if(cmd.equals("clearvars"))
            {commandQueue.add(new ClearVarsCommand());}
        else if(cmd.equals("type") && tokens.size() == 2)
            {commandQueue.add(new TypeCommand(tokens.get(1)));}
        else if(cmd.equals("copy") && tokens.size() == 4 && tokens.get(2).equals("into"))
            {commandQueue.add(new CopyCommand(tokens.get(1), tokens.get(3)));}
        else if((cmd.equals("add") || cmd.equals("subtract") || cmd.equals("multiply") || cmd.equals("divide")) &&
                tokens.size() == 6 && tokens.get(2).equals("and") && tokens.get(4).equals("into"))
            {commandQueue.add(new ArithmeticCommand(cmd, tokens.get(1),tokens.get(3), tokens.get(5)));}
        else if(cmd.equals("help"))
            {help();}
        else if(cmd.equals("about"))
            {about();}
        else
            {System.out.println("Invalid Command");}}
    void help()
    	{System.out.println("\n========== AVAILABLE COMMANDS ==========");
         System.out.println("\nVARIABLE COMMANDS");
         System.out.println("store <variable> as <value>");
         System.out.println("display variable <variable>");
         System.out.println("update <variable> as <value>");
         System.out.println("delete <variable>");
         System.out.println("showvars");
         System.out.println("countvars");
         System.out.println("clearvars");
         System.out.println("type <variable>");
         System.out.println("copy <source> into <destination>");
         System.out.println("\nARITHMETIC COMMANDS");
         System.out.println("add <var1> and <var2> into <result>");
         System.out.println("subtract <var1> and <var2> into <result>");
         System.out.println("multiply <var1> and <var2> into <result>");
         System.out.println("divide <var1> and <var2> into <result>");
         System.out.println("\nOTHER COMMANDS");
         System.out.println("increase <variable> by <number>");
         System.out.println("decrease <variable> by <number>");
         System.out.println("compare <var1> & <var2>");
         System.out.println("about");
         System.out.println("help");
         System.out.println("exit");
         System.out.println("========================================");}
    void about()
    	{System.out.println("\n=========================================");
         System.out.println("MiniLang Interpreter");
         System.out.println("Version : 2.0.0");
         System.out.println("Language : Java");
         System.out.println("Project Type : Command Based Interpreter");
         System.out.println("Supports:");
         System.out.println("- Integer");
         System.out.println("- Float");
         System.out.println("- Boolean");
         System.out.println("- String");
         System.out.println("=========================================");}
    public void executeCommands()
    	{while(!commandQueue.isEmpty())
        	{Command command = commandQueue.poll();
             try
             	{command.execute(variables);}
             catch(InterpreterException e)
             	{System.out.println("Error : " + e.getMessage());}}}}