package command;
import java.util.TreeMap;
import model.Variable;
import exception.InterpreterException;
public class DisplayCommand extends Command
	{private String variable;
     public DisplayCommand(String v)
     	{variable = v;}
    public void execute(TreeMap<String, Variable> variables) throws InterpreterException
    	{if(!variables.containsKey(variable))
            {throw new InterpreterException("Variable Not Found");}
         System.out.print(variable + " = ");
         variables.get(variable).display();}}